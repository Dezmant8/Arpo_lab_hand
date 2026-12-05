"""Verify the guest's serial output through QEMU pipes (no terminal echo)."""

import argparse
from pathlib import Path
import subprocess
import sys
from threading import Timer


def expect(guest, expected, label):
    # Windows select() accepts sockets only. A timeout also bounds a pipe read.
    timeout = Timer(10, guest.kill)
    timeout.start()
    try:
        actual = guest.stdout.read(len(expected))
    finally:
        timeout.cancel()
        timeout.join()
    if len(actual) != len(expected):
        raise RuntimeError(f"{label}: serial output stopped at byte {len(actual)}")
    for offset, (wanted, received) in enumerate(zip(expected, actual)):
        if wanted != received:
            raise RuntimeError(
                f"{label}[{offset}]: expected {wanted:02x}, got {received:02x}"
            )


def verify(image):
    command = [
        "qemu-system-aarch64", "-M", "raspi3b", "-kernel", str(image),
        "-display", "none", "-monitor", "none", "-serial", "stdio",
    ]
    with subprocess.Popen(command, stdin=subprocess.PIPE, stdout=subprocess.PIPE) as guest:
        try:
            expect(guest, b"UART ready\r\n", "startup")
            for label, payload in (
                ("single byte", b"A"),
                ("line endings and NUL", b"Eco\r\n\x00"),
                ("all byte values", bytes(range(256))),
                ("second burst", bytes(reversed(range(256)))),
            ):
                guest.stdin.write(payload)
                guest.stdin.flush()
                expect(guest, payload, label)
                print(f"PASS {label}: {len(payload)} bytes")
        finally:
            if guest.poll() is None:
                guest.terminate()
                try:
                    guest.wait(timeout=2)
                except subprocess.TimeoutExpired:
                    guest.kill()


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("image", type=Path, help="path to kernel8.img")
    args = parser.parse_args()
    try:
        verify(args.image.resolve(strict=True))
    except (OSError, RuntimeError) as error:
        sys.exit(str(error))
