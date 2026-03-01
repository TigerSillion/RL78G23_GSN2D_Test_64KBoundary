# RL78 64K 边界跨越测试记录

## 1. 测试目的

本工程用于复现并验证 RL78 `__far` 指针跨越 `64K` 边界时的行为。

测试目标不是只看一次 `0xFFFF -> 0x10000`，而是系统性检查 `768K` 范围内所有 `64K` 整数倍边界。

本次覆盖的边界如下：

- `0x0FFFF -> 0x10000`
- `0x1FFFF -> 0x20000`
- `0x2FFFF -> 0x30000`
- `0x3FFFF -> 0x40000`
- `0x4FFFF -> 0x50000`
- `0x5FFFF -> 0x60000`
- `0x6FFFF -> 0x70000`
- `0x7FFFF -> 0x80000`
- `0x8FFFF -> 0x90000`
- `0x9FFFF -> 0xA0000`
- `0xAFFFF -> 0xB0000`

`0xB0000` 是本次测试的最后一个边界基址，整体范围仍然限制在 `768K` 以内。

## 2. 测试设计

### 2.1 为什么必须拆成两个地址段赋值

如果把 6 个字节整体放到 `0x...FFFD`，编译器/链接器会报错：

```text
E0562325: Section ".constf_ATFFFD" steps over the border of "64K"
```

因此每个边界必须拆成两个常量对象：

- 前 3 个字节放在 `0x...FFFD`
- 后 3 个字节放在 `0x...0000`

这样可以避免单个 `.constf` section 跨越 `64K` 边界。

### 2.2 为什么每个边界都要使用不同的数据模式

如果所有边界都写成同一组数据，即使指针回卷到了错误位置，也可能“看起来像是对的”，不利于定位问题。

因此本测试为每个边界分配不同的 6 字节模式：

- 边界 1：`01 02 03 04 05 06`
- 边界 2：`11 12 13 14 15 16`
- 边界 3：`21 22 23 24 25 26`
- 边界 4：`31 32 33 34 35 36`
- 边界 5：`41 42 43 44 45 46`
- 边界 6：`51 52 53 54 55 56`
- 边界 7：`61 62 63 64 65 66`
- 边界 8：`71 72 73 74 75 76`
- 边界 9：`81 82 83 84 85 86`
- 边界 10：`91 92 93 94 95 96`
- 边界 11：`A1 A2 A3 A4 A5 A6`

这样一旦跨界后读到了错误块，立刻就能从数据值判断具体“串到了哪一组”。

## 3. 代码实现说明

主测试文件：

- [RL78G23_GSN2D_Test_64KBoundary.c](/e:/E2Sworkspace/202512/RL78G23_GSN2D_Test_64KBoundary/src/RL78G23_GSN2D_Test_64KBoundary.c)

实现要点：

- 每个边界用两段 `#pragma address` 常量定义，避免编译器 section 跨界报错。
- 指针类型使用 `volatile uint8_t __far *`。
- 每次从 `boundary_base - 3` 开始读取，共连续读取 6 次。
- 每一步同时记录：
  - 当前指针地址
  - 当前读取数据
  - 地址是否符合预期
  - 数据是否符合预期
- 结果保存在以下数组，便于在调试器中直接观察：
  - `g_data_readout[11][6]`
  - `g_addr_readout[11][6]`
  - `g_value_match[11][6]`
  - `g_addr_match[11][6]`
  - `g_boundary_pass[11]`

## 4. 串口输出设计

为了便于脱离调试器直接观察结果，程序增加了结构化串口打印。

输出格式如下：

```text
=== RL78 64K BOUNDARY TEST BEGIN ===
CASE=01 BASE=0x010000 RESULT=F
  STEP=00 ADDR=0x00FFFD DATA=0x01 EXP_ADDR=0x00FFFD EXP_DATA=0x01 ADDR_OK=1 DATA_OK=1
  STEP=01 ADDR=0x00FFFE DATA=0x02 EXP_ADDR=0x00FFFE EXP_DATA=0x02 ADDR_OK=1 DATA_OK=1
  ...
SUMMARY FAIL=11 PASS=00 TOTAL=11
=== RL78 64K BOUNDARY TEST END ===
```

字段说明：

- `CASE`：边界编号，范围 `01` 到 `11`
- `BASE`：本组测试对应的目标边界基址
- `RESULT`：本组是否整体通过，`P` 为通过，`F` 为失败
- `STEP`：当前组内的第几个采样点
- `ADDR`：实际读取时的指针地址
- `DATA`：实际读取的数据
- `EXP_ADDR`：理论上应当访问的地址
- `EXP_DATA`：理论上应当读取到的数据
- `ADDR_OK`：实际地址是否与预期一致
- `DATA_OK`：实际数据是否与预期一致
- `SUMMARY`：总失败数、总通过数和总测试数

## 5. 预期行为

如果 `__far` 指针跨 `64K` 边界是正确的，那么对于每一组测试，都应满足：

- 地址连续递增
- 数据连续读到当前边界对应的 6 字节模式

例如边界 2 的理论值应为：

- 预期地址：
  - `0x1FFFD`
  - `0x1FFFE`
  - `0x1FFFF`
  - `0x20000`
  - `0x20001`
  - `0x20002`
- 预期数据：
  - `11 12 13 14 15 16`

## 6. 实际测试结果

### 6.1 数据读取结果

实际观测到的 `g_data_readout`：

```text
g_data_readout[0]  = 01 02 03 D0 00 01
g_data_readout[1]  = 11 12 13 04 05 06
g_data_readout[2]  = 21 22 23 14 15 16
g_data_readout[3]  = 31 32 33 24 25 26
g_data_readout[4]  = 41 42 43 34 35 36
g_data_readout[5]  = 51 52 53 44 45 46
g_data_readout[6]  = 61 62 63 54 55 56
g_data_readout[7]  = 71 72 73 64 65 66
g_data_readout[8]  = 81 82 83 74 75 76
g_data_readout[9]  = 91 92 93 84 85 86
g_data_readout[10] = A1 A2 A3 94 95 96
```

### 6.2 地址读取结果

实际观测到的 `g_addr_readout`：

```text
g_addr_readout[0]  = 0x0FFFD 0x0FFFE 0x0FFFF 0x00000 0x00001 0x00002
g_addr_readout[1]  = 0x1FFFD 0x1FFFE 0x1FFFF 0x10000 0x10001 0x10002
g_addr_readout[2]  = 0x2FFFD 0x2FFFE 0x2FFFF 0x20000 0x20001 0x20002
g_addr_readout[3]  = 0x3FFFD 0x3FFFE 0x3FFFF 0x30000 0x30001 0x30002
g_addr_readout[4]  = 0x4FFFD 0x4FFFE 0x4FFFF 0x40000 0x40001 0x40002
g_addr_readout[5]  = 0x5FFFD 0x5FFFE 0x5FFFF 0x50000 0x50001 0x50002
g_addr_readout[6]  = 0x6FFFD 0x6FFFE 0x6FFFF 0x60000 0x60001 0x60002
g_addr_readout[7]  = 0x7FFFD 0x7FFFE 0x7FFFF 0x70000 0x70001 0x70002
g_addr_readout[8]  = 0x8FFFD 0x8FFFE 0x8FFFF 0x80000 0x80001 0x80002
g_addr_readout[9]  = 0x9FFFD 0x9FFFE 0x9FFFF 0x90000 0x90001 0x90002
g_addr_readout[10] = 0xAFFFD 0xAFFFE 0xAFFFF 0xA0000 0xA0001 0xA0002
```

## 7. 结果分析

### 7.1 第 1 组边界

在第一组中：

- 地址从 `0x0FFFF` 跳到了 `0x00000`
- 数据变成了 `D0 00 01`

这说明指针跨界后回卷到了 `0x00000`，而不是正确进入 `0x10000`。

### 7.2 第 2 组到第 11 组边界

在后续各组中，都出现了相同规律：

- `0x1FFFF -> 0x10000`
- `0x2FFFF -> 0x20000`
- `0x3FFFF -> 0x30000`
- ...
- `0xAFFFF -> 0xA0000`

也就是说，高位地址的进位没有被正确保留。

数据结果也印证了这一点：

- 第 2 组理论应读到：`14 15 16`
- 实际读到：`04 05 06`
- 第 3 组理论应读到：`24 25 26`
- 实际读到：`14 15 16`
- 第 4 组理论应读到：`34 35 36`
- 实际读到：`24 25 26`

这证明跨界后的读取并没有进入正确的下一块 `64K` 区域，而是回到了当前块编号对应的 `0x...0000` 起始位置。

### 7.3 失败规律总结

失败规律可以概括为：

- 低 16 位在 `0xFFFF` 之前递增正常
- 到达 `0xFFFF` 后，地址跳转为 `N0000`
- 正确的 `(N+1)0000` 没有被访问到

这个问题在 `768K` 范围内所有测试边界上都可以稳定复现。

## 8. 最终结论

本项目已经成功复现 RL78 `__far` 指针跨 `64K` 边界异常的问题。

结论如下：

- `__far` 指针在边界前访问正常
- `__far` 指针跨越 `64K` 边界时地址进位异常
- 地址在 `0xXXXXFFFF` 后回卷到 `0xXXXX0000`
- 正确的下一块地址 `0x(X+1)0000` 没有被访问到
- 该问题在 `768K` 范围内的全部已测边界上均稳定复现

可以用一句话概括为：

```text
0x0FFFF -> 0x00000
0x1FFFF -> 0x10000
0x2FFFF -> 0x20000
...
0xAFFFF -> 0xA0000
```

这就是本工程要复现的 `64K` 边界跨越问题。

## 9. 建议观察点

调试时建议重点观察：

- `g_data_readout`
- `g_addr_readout`
- `g_value_match`
- `g_addr_match`
- `g_boundary_pass`
- 串口结构化输出

判断方式：

- 如果 `g_addr_match[x][3..5] == 0`，说明地址跨界后发生了回卷
- 如果 `g_value_match[x][3..5] == 0`，说明跨界后读到了错误数据
- 如果 `g_boundary_pass[x] == 0`，说明该边界整组测试失败

## 10. 复现结论说明

本结果不是随机噪声，也不是单点偶发错误。

从所有边界的结果来看，故障模式非常稳定、重复性非常高，因此本工程适合作为 RL78 `64K` 边界问题的专用复现和回归测试工程。
