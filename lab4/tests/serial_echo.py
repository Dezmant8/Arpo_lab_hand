"""Verify the guest's serial output through QEMU pipes (no terminal echo)."""

import argparse
import os
from pathlib import Path
import select
import subprocess
import sys
import time


def expect(stream, expected, label):
    deadline = time.monotonic() + 10
    offset = 0
    while offset < len(expected):
        timeout = max(0, deadline - time.monotonic())
        if not select.select([stream], [], [], timeout)[0]:
            raise RuntimeError(f"{label}: timeout at byte {offset}")
        chunk = os.read(stream.fileno(), len(expected) - offset)
        if not chunk:
            raise RuntimeError(f"{label}: serial port closed at byte {offset}")
        for value in chunk:
            if expected[offset] != value:
                raise RuntimeError(
                    f"{label}[{offset}]: expected {expected[offset]:02x}, got {value:02x}"
                )
            offset += 1


def verify(image):
    command = [
        "qemu-system-aarch64", "-M", "raspi3b", "-kernel", str(image),
        "-display", "none", "-monitor", "none", "-serial", "stdio",
    ]
    with subprocess.Popen(command, stdin=subprocess.PIPE, stdout=subprocess.PIPE) as guest:
        try:
            expect(guest.stdout, b"UART ready\r\n", "startup")
            for label, payload in (
                ("single byte", b"A"),
                ("line endings and NUL", b"Eco\r\n\x00"),
                ("all byte values", bytes(range(256))),
                ("second burst", bytes(reversed(range(256)))),
            ):
                guest.stdin.write(payload)
                guest.stdin.flush()
                expect(guest.stdout, payload, label)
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
