import ctypes

lib = ctypes.CDLL("./hamming.so")

lib.encode.argtypes = [ctypes.c_uint8]
lib.encode.restype = ctypes.c_uint8

lib.decode.argtypes = [ctypes.c_uint8]
lib.decode.restype = ctypes.c_uint8

expected = [
    0b0000000,
    0b0000111,
    0b0011001,
    0b0011110,
    0b0101010,
    0b0101101,
    0b0110011,
    0b0110100,
    0b1001011,
    0b1001100,
    0b1010010,
    0b1010101,
    0b1100001,
    0b1100110,
    0b1111000,
    0b1111111
]

passed = 0
failed = 0


def check(result, expected, name):
    global passed, failed

    if result == expected:
        passed += 1
        print(f"PASS: {name}")
    else:
        failed += 1
        print(f"FAIL: {name}")
        print(f"Expected: {expected:08b}")
        print(f"Received: {result:08b}")


# TEST 1: Encoding

print("\n\nencoding starded\n\n")
for data in range(16):
    check(
        lib.encode(data),
        expected[data],
        f"Encode {data:04b}"
    )


# TEST 2: Decoding without errors

print("\n\ndecoding starded\n\n")
for data in range(16):
    check(
        lib.decode(expected[data]),
        data,
        f"Decode {expected[data]:07b}"
    )


# TEST 3: Single-bit error correction

print("\n\nerror starded\n\n")
for data in range(16):
    for bit in range(7):

        corrupted = expected[data] ^ (1 << bit)

        check(
            lib.decode(corrupted),
            data,
            f"Correct {corrupted:07b}, bit {bit}"
        )


# FINAL RESULT

print("\n------------------------")
print(f"Passed: {passed}/144")
print(f"Failed: {failed}/144")
print("------------------------")

if failed > 0:
    exit(1)

exit(0)