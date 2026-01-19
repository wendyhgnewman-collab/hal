#!/usr/bin/env bash
set -euo pipefail

# One-shot build + pack for RK3576 cpu3 HAL demo (ethercat_rk3576)
# - builds ap_project into TestDemo.bin
# - copies to cpu3.bin in this folder
# - packs amp.img using local mkimage + amp_linux.its

ROOT="/home/zenbot-slj/Desktop/zebot_robot/amp-maker/hal"
THIS_DIR="${ROOT}/ethercat_rk3576"
PROJ_GCC="${THIS_DIR}/ap_project/GCC"

CPU_ID="${1:-3}"
if [[ "${CPU_ID}" != "3" ]]; then
  echo "Only cpu3 is supported by this demo script for now."
  echo "usage: $0 [3]"
  exit 1
fi

echo "[1/3] Build HAL demo (cpu${CPU_ID})"
cd "${PROJ_GCC}"
make clean
make -j"$(nproc)" \
  CUR_CPU=3 \
  FIRMWARE_CPU_BASE=0x41800000 DRAM_SIZE=0x00800000 \
  SRAM_BASE=0x3FF80000 SRAM_SIZE=0x00080000 \
  SHMEM_BASE=0x47800000 SHMEM_SIZE=0x00400000 \
  LINUX_RPMSG_BASE=0x47c00000 LINUX_RPMSG_SIZE=0x00600000

echo "[2/3] Copy cpu3.bin"
cp -f "${PROJ_GCC}/TestDemo.bin" "${THIS_DIR}/cpu3.bin"
cp -f "${PROJ_GCC}/TestDemo.elf" "${THIS_DIR}/cpu3.elf"

echo "[3/3] Pack amp.img"
cd "${THIS_DIR}"
./mkimage -f amp_linux.its -E -p 0x1c00 amp.img

echo "OK: ${THIS_DIR}/amp.img"

