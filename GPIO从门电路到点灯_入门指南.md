# GPIO 入门：从门电路到点亮 LED（GD32F407 · 天空星扩展板）

> 说明：原语雀页面是动态渲染、抓不到正文，这份是我按同一主题、**对着你这块 GD32F407 天空星板**重写的。概念部分通用，配置/代码部分针对你的硬件（LED=PD8~PD15 高电平亮、总开关 PC6 低电平开）。

---

## 0. 一条主线先记住

```
门电路 → 只有 0/1 两种电平 → GPIO 引脚就是 MCU 对外的“一根可控的 0/1 线”
        → 让某根线输出 1（高电平）→ 通过限流电阻喂给 LED → 灯亮
```
单片机点灯，本质就是**用程序去控制一根引脚是高还是低**。别的外设（按键、蜂鸣器、屏幕）都是这件事的放大版。

---

## 1. 门电路与“高低电平”——数字世界只有两个数

- 电路里不谈“多少伏”，只谈两个状态：**高电平=1**（约 3.3V）、**低电平=0**（约 0V）。
- 三个最基本的逻辑门，理解它们就懂了“数字电路怎么做判断”：

| 门 | 口诀 | 例子 |
|---|---|---|
| 与门 AND | 全 1 才 1 | 两个开关都按下才通 |
| 或门 OR | 有 1 就 1 | 任一开关按下就通 |
| 非门 NOT | 取反 | 1 变 0、0 变 1 |

> 你不用自己搭门电路——MCU 内部已经由几亿个这样的门组成。**你要做的是站在引脚这一层，决定它输出 0 还是 1。**

---

## 2. GPIO 是什么

**GPIO = General Purpose Input/Output，通用输入输出口。** 一根引脚能干两件事：

- **输出（Output）**：由你的程序决定它是高还是低 → 用来驱动 LED、蜂鸣器、电机。
- **输入（Input）**：读外部电平是高还是低 → 用来读按键、传感器。

本篇只讲**输出**这条线（点灯）。

---

## 3. GPIO 内部结构（够用版）

一根输出引脚，背后有个“输出驱动器”，两种接法你必须分清：

### 推挽输出（Push-Pull）✅ 点灯就用它
- 内部上下两个开关管：要高就接 VCC，要低就接 GND，**高低都有力气**。
- 能**主动拉高、也能主动拉低**，驱动 LED 干脆利落。

### 开漏输出（Open-Drain）
- 只有“拉低”的管子，**自己输不出高电平**，高电平要靠外部上拉电阻。
- 用在 I2C、电平转换、多个设备共线等场景。点灯**不用**它。

### 输入的上拉/下拉（顺带知道）
- 引脚悬空时电平会乱跳。**上拉**=默认拉到高，**下拉**=默认拉到低，给它一个确定状态。读按键时常用。

> 记忆点：**输出点灯 = 推挽（Push-Pull, PP）**。看到 `GPIO_OTYPE_PP` 就是它。

---

## 4. LED 怎么被点亮——硬件三件事

1. **LED 单向导通**：电流只能从正极（长脚/阳极）流向负极，方向接反不亮。
2. **必须串限流电阻**，否则电流过大烧 LED/烧引脚。
   - 公式：`R = (电源电压 − LED压降Vf) / 目标电流I`
   - 例：3.3V 供电、红灯 Vf≈2V、想要 5mA → `R = (3.3−2)/0.005 = 260Ω`，取 270Ω。
3. **电流方向两种接法**（理解概念）：
   - **拉电流/source**：引脚输出**高**→灯亮（高电平有效）。
   - **灌电流/sink**：引脚输出**低**→灯亮（低电平有效）。

> 你的板子（厂家已确认，照抄即可）：
> - **LED1~LED8 = PD8~PD15，高电平亮**（输出 1 点亮）。
> - **总开关 PC6 = 低电平开**（PNP 控制总电源）。**不先把 PC6 拉低，8 个灯永远不亮——这是头号新手坑。**

---

## 5. 配置步骤——GD32F407 “五步点灯法”

| 步 | 做什么 | 库函数 | 背后动的寄存器（≈STM32F4） |
|---|---|---|---|
| ① | 打开 GPIO 端口时钟 | `rcu_periph_clock_enable()` | RCU 时钟使能（不开=白干） |
| ② | 设引脚为输出模式 | `gpio_mode_set()` | GPIO_CTL（≈MODER） |
| ③ | 设输出类型/速度 | `gpio_output_options_set()` | GPIO_OMODE/OSPD（≈OTYPER/OSPEEDR） |
| ④ | 写高/写低 | `gpio_bit_set()` / `gpio_bit_reset()` | GPIO_BOP（≈BSRR） |
| ⑤ | 主循环里维持/翻转 | — | 读 `gpio_input_bit_get`=GPIO_ISTAT（≈IDR） |

> **第①步最常被忘**：GD32/STM32 默认关掉各外设时钟省电，不 `rcu_periph_clock_enable` 开端口，配了也没反应。

---

## 6. 上手代码（你的板子，复制能跑）

### 6.1 点亮 LED1（最小可运行）
```c
#include "gd32f4xx.h"

void led1_on(void) {
    // ① 开时钟：LED 在 GPIOD，总开关 PC6 在 GPIOC，两个都要开
    rcu_periph_clock_enable(RCU_GPIOC);
    rcu_periph_clock_enable(RCU_GPIOD);

    // ② ③ PC6 总开关：推挽输出
    gpio_mode_set(GPIOC, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO_PIN_6);
    gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_6);
    gpio_bit_reset(GPIOC, GPIO_PIN_6);   // ④ 拉低 = 打开总电源（关键！）

    // ② ③ PD8 = LED1：推挽输出
    gpio_mode_set(GPIOD, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO_PIN_8);
    gpio_output_options_set(GPIOD, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_8);
    gpio_bit_set(GPIOD, GPIO_PIN_8);     // ④ 拉高 = 点亮 LED1
}

int main(void) {
    led1_on();
    while (1) { }                        // ⑤ 灯常亮
    return 0;
}
```

### 6.2 让 LED1 闪烁
```c
void delay_ms(uint32_t n){ while(n--){ for(volatile int i=0;i<8000;i++); } } // 粗略延时

int main(void) {
    led1_on();                           // 复用上面的初始化（已点亮）
    while (1) {
        gpio_bit_set(GPIOD,   GPIO_PIN_8); // 亮
        delay_ms(300);
        gpio_bit_reset(GPIOD, GPIO_PIN_8); // 灭
        delay_ms(300);
    }
}
```
> 8 个灯一起控制：PD8~PD15 连续，可用 `GPIO_PIN_8|GPIO_PIN_9|...|GPIO_PIN_15` 一次设置。

---

## 7. 烧录与硬件自检（动手顺序）

1. **接线/供电**：插 USB，核心板电源指示灯亮；万用表量 3.3V 轨在 3.2~3.4V。
2. **建工程**：用你文件夹里现成的 `GD32F407_Template` 模板，把上面代码放进 `main.c`。
3. **编译烧录**：Keil 编译无错 → 用 DAP/ST-Link 下载到板子。
4. **看现象**：LED1 亮 = PC6 总开关 + GPIO 输出都正常，链路打通 ✅。
5. **不亮就按第 8 节排查。**

---

## 8. 新手三大坑（不亮先查这三个）

1. **PC6 没拉低** → 8 灯全灭。这是本板最高频错误，先确认 `gpio_bit_reset(GPIOC, GPIO_PIN_6)` 写了。
2. **没开时钟** → `rcu_periph_clock_enable` 漏了哪个端口，那个口就是死的。
3. **电平/方向反了** → 本板是“高电平亮”，写成 `reset` 就灭；通用板若是“低电平亮”则相反。

---

### 一句话总结
点灯 = **开时钟 → 配推挽输出 → 写电平**；你的板子额外多一步**先拉低 PC6 开总开关**。把这条链路跑通，按键、蜂鸣器、屏幕都是同一套路的延伸。
