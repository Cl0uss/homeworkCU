import ctypes
import subprocess
import sys
from pathlib import Path

TEST_DIR = Path(__file__).resolve().parent
ROOT = TEST_DIR.parents[2] / 'hw2'
LIB = TEST_DIR / 'flight_tests.so'
TESTS = ['test_initialization', 'test_booking', 'test_multiple_bookings', 'test_invalid_seat', 'test_negative_seat', 'test_empty_passenger', 'test_duplicate_booking', 'test_cancellation', 'test_empty_seat_cancellation', 'test_unauthorized_cancellation', 'test_rebooking', 'test_full_flight', 'test_same_seat_threads', 'test_different_seat_threads', 'test_stress', 'test_worker_result', 'test_invalid_cancellation']
if len(sys.argv) == 2:
    lib = ctypes.CDLL(str(LIB))
    test = getattr(lib, sys.argv[1])
    test.argtypes = []
    test.restype = ctypes.c_int
    sys.exit(0 if test() == 1 else 1)

subprocess.run(['g++', '-std=c++17', '-pthread', '-shared', '-fPIC', 'flight.cpp', '-I', str(ROOT), str(TEST_DIR / 'test_bridge.cpp'), '-o', str(LIB)], cwd=ROOT, check=True)
subprocess.run(['g++', '-std=c++17', '-pthread', 'flight.cpp', 'main.cpp', '-o', 'airport'], cwd=ROOT, check=True)
passed = 0
for n, name in enumerate(TESTS, 1):
    try:
        result = subprocess.run([sys.executable, __file__, name], timeout=10)
        ok = result.returncode == 0
    except subprocess.TimeoutExpired:
        ok = False
    print(f'Test {n:02} {name}: {"PASS" if ok else "FAIL"}', flush=True)
    passed += ok
print(f'{passed}/17 passed')
sys.exit(0 if passed == 17 else 1)
