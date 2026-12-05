#!/bin/bash
cd "$(dirname "$0")" || exit 1
set --
if [ "$(uname -s)" = Darwin ]; then
  set -- -display cocoa
fi
qemu-system-aarch64 \
  -M raspi3b \
  -kernel kernel8.img \
  -serial stdio \
  -d guest_errors,unimp -D qemu.log \
  -trace enable=2835_mbox* \
  "$@"
