# RL78 64K Boundary Cross Test Record

Chinese version:

- [Readme_CN.md](/e:/E2Sworkspace/202512/RL78G23_GSN2D_Test_64KBoundary/Docs/Readme_CN.md)

## 1. Purpose

This project is used to reproduce and verify the RL78 `__far` pointer cross-`64K` boundary behavior.

The goal is not just to test a single `0xFFFF -> 0x10000` transition, but to check every `64K` integer boundary within `768K`.

Covered boundaries:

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

Upper limit is kept within `768K`, so `0xB0000` is the last tested boundary base address.

## 2. Test Design

### 2.1 Why the constant data must be split into 2 address blocks

If 6 bytes are placed directly at `0x...FFFD`, the linker/compiler reports an error similar to:

```text
E0562325: Section ".constf_ATFFFD" steps over the border of "64K"
```

So each boundary test case must be split into two separate constant objects:

- first 3 bytes at `0x...FFFD`
- next 3 bytes at `0x...0000`

This avoids section placement crossing a `64K` boundary during build.

### 2.2 Why each boundary uses different data

If every boundary uses the same pattern, then a rollover bug is hard to identify because the wrong data may still look valid.

So each boundary uses a unique 6-byte sequence:

- boundary 1: `01 02 03 04 05 06`
- boundary 2: `11 12 13 14 15 16`
- boundary 3: `21 22 23 24 25 26`
- boundary 4: `31 32 33 34 35 36`
- boundary 5: `41 42 43 44 45 46`
- boundary 6: `51 52 53 54 55 56`
- boundary 7: `61 62 63 64 65 66`
- boundary 8: `71 72 73 74 75 76`
- boundary 9: `81 82 83 84 85 86`
- boundary 10: `91 92 93 94 95 96`
- boundary 11: `A1 A2 A3 A4 A5 A6`

With this design, a rollback can be identified immediately.

## 3. Implementation Summary

Source file:

- [RL78G23_GSN2D_Test_64KBoundary.c](/e:/E2Sworkspace/202512/RL78G23_GSN2D_Test_64KBoundary/src/RL78G23_GSN2D_Test_64KBoundary.c)

Key implementation points:

- Each boundary uses two `#pragma address` constants to avoid linker section overflow.
- A `volatile uint8_t __far *` pointer starts from `boundary_base - 3`.
- The pointer is incremented 6 times continuously.
- For each read, both the dereferenced byte and the pointer address are captured.
- Results are stored in arrays for debugger observation:
  - `g_data_readout[11][6]`
  - `g_addr_readout[11][6]`
  - `g_value_match[11][6]`
  - `g_addr_match[11][6]`
  - `g_boundary_pass[11]`

## 4. Expected Behavior

For each boundary:

- the read data should match the 6-byte pattern assigned to that boundary
- the pointer address should advance continuously across the boundary

Example for boundary 2:

- expected addresses:
  - `0x1FFFD`
  - `0x1FFFE`
  - `0x1FFFF`
  - `0x20000`
  - `0x20001`
  - `0x20002`
- expected data:
  - `11 12 13 14 15 16`

## 5. Actual Observed Result

The observed debugger data shows that the behavior is reproducible and highly regular.

### 5.1 Data readout

Observed `g_data_readout`:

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

### 5.2 Address readout

Observed `g_addr_readout`:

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

## 6. Result Analysis

### 6.1 Boundary 1

For the first boundary:

- address increments from `0x0FFFF` to `0x00000`
- data becomes `D0 00 01`

This means the pointer wrapped to address `0x00000`, not `0x10000`.

### 6.2 Boundary 2 to Boundary 11

For all later boundaries:

- `0x1FFFF -> 0x10000`
- `0x2FFFF -> 0x20000`
- `0x3FFFF -> 0x30000`
- ...
- `0xAFFFF -> 0xA0000`

That means the upper address region is lost during pointer increment across each `64K` boundary.

The data confirms the same effect:

- boundary 2 expected after crossing: `14 15 16`
- actual after crossing: `04 05 06`
- boundary 3 expected after crossing: `24 25 26`
- actual after crossing: `14 15 16`
- boundary 4 expected after crossing: `34 35 36`
- actual after crossing: `24 25 26`

This proves the read does not continue into the correct next `64K` block.
Instead, it rolls back to the low part of the current `64K` index space.

### 6.3 Pattern of failure

The rollover pattern is:

- low 16 bits increment normally up to `0xFFFF`
- after `0xFFFF`, the address becomes `N0000`, not `(N+1)0000`
- equivalently, the carry into the higher region is not preserved

This behavior is stable and repeatable for all tested `64K` boundaries up to `0xB0000`.

## 7. Conclusion

This test successfully reproduces the RL78 `64K` boundary crossing issue.

Observed conclusion:

- `__far` pointer dereference before the boundary is correct
- `__far` pointer increment across `64K` boundary is incorrect
- after crossing `0xXXXXFFFF`, the address rolls back to `0xXXXX0000`
- the correct next block `0x(X+1)0000` is not reached
- the issue is reproducible across all tested boundaries within `768K`

In short:

```text
0x0FFFF -> 0x00000
0x1FFFF -> 0x10000
0x2FFFF -> 0x20000
...
0xAFFFF -> 0xA0000
```

This is a clear reproduction of the `64K` boundary crossing problem.

## 8. Recommended Debug Observation Points

During debugging, check:

- `g_data_readout`
- `g_addr_readout`
- `g_value_match`
- `g_addr_match`
- `g_boundary_pass`

Recommended interpretation:

- if `g_addr_match[x][3..5] == 0`, address rollover happened
- if `g_value_match[x][3..5] == 0`, cross-boundary data fetch failed
- if `g_boundary_pass[x] == 0`, that boundary failed as a whole

## 9. Reproducibility Statement

This result is not random.

The captured output shows a clean and consistent failure pattern across multiple boundaries, which makes this project suitable as a dedicated regression/reproduction test case for RL78 `64K` boundary investigation.
