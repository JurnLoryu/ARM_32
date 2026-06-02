# ARM_32 — GD32F407 / 天空星扩展板 学习与课程资料

> 基于 **GD32F407**（兆易创新，Cortex-M4）与「天空星」扩展板的嵌入式学习笔记、Keil 工程模板与课程内容。
> Embedded learning notes, Keil project templates and course materials for the GD32F407 MCU + "天空星" expansion board.

![MCU](https://img.shields.io/badge/MCU-GD32F407-1F6FEB)
![IDE](https://img.shields.io/badge/IDE-Keil%20MDK-6E56CF)
![lib](https://img.shields.io/badge/lib-标准外设库-2EA043)

---

## 📂 目录结构

| 路径 | 内容 |
|---|---|
| `📄 GD32F407_学习论文.md` | GD32F407 学习总结 |
| `📄 GPIO从门电路到点灯_入门指南.md` | 从门电路到点灯的 GPIO 入门 |
| `📄 天空星扩展板_开发速查手册.md` | 扩展板开发速查 |
| `📄 天空星扩展板完整引脚定义.md` | 完整引脚定义表 |
| `📄 GD32扩展板原理图.pdf` | 扩展板原理图 |
| `📄 演讲题目.md` | 课程/演讲选题 |
| `📁 模板/` | `GD32F407_Template_max` 系列 Keil 工程模板（max ~ max17，逐步扩展） |
| `📁 课程/` | 课程内容，按天组织（`day01` ~ `day05`） |
| `📁 课程制作内容/` | 课程示例工程：`LED`、`04GD32F407_GPIO_mode`、`GD32F407_Template_min/max` 等 |

---

## 🛠 环境

- **芯片**：GD32F407（Cortex-M4，兆易创新）
- **IDE**：Keil MDK（μVision）
- **库**：GD32F4xx 标准外设库（Standard Peripheral Library）
- **板子**：天空星 GD32F407 + 扩展板

打开任一工程目录下的 `*.uvprojx` 即可在 Keil 中编译、下载。

---

## 📦 说明

- 仓库**只收源码与工程文件**；Keil 编译产物（`Objects/`、`Listings/`、`*.o/*.axf/*.crf/*.d/*.lst/*.map` 等）已通过 `.gitignore` 排除，保持仓库干净。
- GD32 标准外设库源码随工程附带，便于直接编译；版权归兆易创新。

> 学习用途，按需取用。
