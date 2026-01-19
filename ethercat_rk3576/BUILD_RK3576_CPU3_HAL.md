# RK3576（CPU3）HAL 编译与打包 amp.img 操作说明（在 hal/build 下）

目标：把 HAL 裸机固件编译成 `cpu3.bin`，并用 `mkimage` + `amp_linux.its` 打包生成 `amp.img`。

## 0. 前置条件（交叉编译器）

本工程 Cortex-A 64bit 默认使用 `aarch64-none-elf-` 工具链（裸机）。

- 如果你的工具链不在 PATH 里，请先设置：

```
export CROSS_COMPILE=/你的工具链路径/bin/aarch64-none-elf-
```

可用下面命令确认：

```
${CROSS_COMPILE}gcc --version
```

## 1. 编译 HAL（生成 TestDemo.bin）

进入 rk3576-64 的 GCC 工程目录：

```
cd /home/zenbot-slj/Desktop/zebot_robot/amp-maker/hal/project/rk3576-64/GCC
```

按 cpu3 的内存规划编译（与 `GCC/build.sh` 一致）：

```
make clean
make -j$(nproc) \
  CUR_CPU=3 \
  FIRMWARE_CPU_BASE=0x41800000 DRAM_SIZE=0x00800000 \
  SRAM_BASE=0x3FF80000 SRAM_SIZE=0x00080000 \
  SHMEM_BASE=0x47800000 SHMEM_SIZE=0x00400000 \
  LINUX_RPMSG_BASE=0x47c00000 LINUX_RPMSG_SIZE=0x00600000
```

编译结束后，本目录会得到：

- `TestDemo.elf`
- `TestDemo.bin`

## 2. 准备 cpu3.bin（放到 hal/build）

把 `TestDemo.bin` 复制成 `cpu3.bin`（供 its 引用）：

```
cp -f /home/zenbot-slj/Desktop/zebot_robot/amp-maker/hal/project/rk3576-64/GCC/TestDemo.bin \
      /home/zenbot-slj/Desktop/zebot_robot/amp-maker/hal/build/cpu3.bin
```

（可选）同时保存 elf 方便调试：

```
cp -f /home/zenbot-slj/Desktop/zebot_robot/amp-maker/hal/project/rk3576-64/GCC/TestDemo.elf \
      /home/zenbot-slj/Desktop/zebot_robot/amp-maker/hal/build/cpu3.elf
```

## 3. 打包生成 amp.img（在 hal/build 下执行）

进入 build 目录并打包：

```
cd /home/zenbot-slj/Desktop/zebot_robot/amp-maker/hal/build
./mkimage -f amp_linux.its -E -p 0x1c00 amp.img
```

产物：

- `/home/zenbot-slj/Desktop/zebot_robot/amp-maker/hal/build/amp.img`

## 4. 常见问题

- 如果报 `aarch64-none-elf-gcc: command not found`：说明裸机工具链未安装或未设置 `CROSS_COMPILE`。
- 如果打包时提示找不到 `cpu3.bin`：确认 `hal/build/cpu3.bin` 是否存在且文件名一致。

