#!/usr/bin/env python3
#
#   ChibiOS - Copyright (C) 2006-2026 Giovanni Di Sirio.
#
#   Licensed under the Apache License, Version 2.0 (the "License");
#   you may not use this file except in compliance with the License.
#   You may obtain a copy of the License at
#
#       http://www.apache.org/licenses/LICENSE-2.0
#
#   Unless required by applicable law or agreed to in writing, software
#   distributed under the License is distributed on an "AS IS" BASIS,
#   WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
#   See the License for the specific language governing permissions and
#   limitations under the License.
#
"""
Generates the CH32H417 device header.

usage: gen_ch32h417_header.py <registers.json> <ch32v407.h> <output header>

registers.json holds the register tables of the CH32H417 reference manual:
name, chapter, offset and bit fields. The blocks that the CH32H417 shares with
the CH32V407 take their types and field names from the CH32V407 header, so
that the same drivers work on both: a register is accepted if the manual has
one at that offset, a field if the manual has one on exactly those bits. What
is not confirmed is left out and reported. The fields that only the manual has
are added with the names of the manual, the other blocks come from the manual
alone.
"""
import json, re, sys

regs = json.load(open(sys.argv[1], encoding="utf-8"))
v407 = open(sys.argv[2], encoding="utf-8").read()
report = []

def chapter(r):
    m = re.match(r"Chapter (\d+)", r["chapter"])
    return int(m[1]) if m else 0

def fields(r):
    """(low bit, width, name) of each field of a manual register."""
    out = []
    for f in r["fields"]:
        name = re.sub(r"\[.*?\]", "", f["name"]).split("/")[-1].strip()
        if name.lower().startswith("reserved") or not re.fullmatch(r"\w+", name):
            continue
        m = re.fullmatch(r"\[?(\d+)(?::(\d+))?\]?", f["bits"])
        if m:
            hi = int(m[1]); lo = int(m[2]) if m[2] else hi
            out.append((lo, hi - lo + 1, name))
    return out

# Fields that the tables of the manual get wrong or do not name one by one.
KEEP = re.compile(r"ADC_SAMPTR\d_SMP\d+|ADC_AUX_ADC_SMP_SEL\d+|ADC_STATR_RSTN|"
                  r"GPTM_DMAADR_DMAADR|CAN_INTENR_FMPIE1|CAN_ERRSR_LEC|CAN_RXMDTR_FMI|"
                  r"ETH_MACCR_\w+|ETH_MMC\w+")

# Shared blocks: CH32V407 type, chapter of the manual.
SHARED = [("ADC", 11), ("ADTM", 14), ("GPTM", 15), ("BCTM", 16), ("DAC", 18),
          ("USART", 19), ("I2C", 21), ("SPI", 23), ("CAN", 28), ("RNG", 30),
          ("ETH", 31), ("RTC", 6), ("IWDG", 7), ("WWDG", 8), ("CRC", 5)]

def manual(ch):
    d = {}
    for r in regs:
        if chapter(r) == ch and r["offset"]:
            for o in re.findall(r"0x[0-9A-Fa-f]+", r["offset"]):
                d.setdefault(int(o, 16), []).append(r)
    return d

def struct(t):
    m = re.search(r"/\*\*(?:(?!\*/).)*\*/\ntypedef struct \{\n(?:(?!typedef).)*?\} %s_TypeDef;\n" % t, v407, re.S)
    return m[0]

def fieldblocks(t):
    """Field definitions of a type: register name and lines."""
    return re.findall(r"/\* (%s_\w+) \*/\n((?:#define.*\n)+)" % t, v407)

out_types, out_fields = [], []

for t, ch in SHARED:
    man, s = manual(ch), struct(t)
    offs = {}
    for name, arr, o in re.findall(r"(\w+)(\[\d+\])?;\s*/\* (0x[0-9A-F]+)", s):
        offs[name] = int(o, 16)
        if int(o, 16) not in man and not (t, name) in (("CAN", "RXMDLR1"), ("CAN", "RXMDHR1")):
            report.append("%s.%s: no register at %s in the manual" % (t, name, o))
    if t == "ADTM" or t == "GPTM":
        # Some general purpose timers have 32 bits counters and all the
        # registers accept 32 bits accesses.
        s = re.sub(r"__IO uint16_t  (CNT|ATRLR|CHCVR\d);([^\n]*)\n       uint16_t  RESERVED\d+;", r"__IO uint32_t  \1;\2", s)
        s = re.sub(r"__IO uint16_t  CHCVR3;", "__IO uint32_t  CHCVR3;", s)
    out_types.append(s)
    body = ["/*===========================================================================*/",
            "/* %-74s*/" % (t + " fields."),
            "/*===========================================================================*/\n"]
    for reg, lines in fieldblocks(t):
        mem = reg[len(t) + 1:]
        off = next((offs[k] for k in (mem, mem + "0", mem + "1") if k in offs), None)
        cands = [f for r in man.get(off, []) for f in fields(r)] if off is not None else []
        have, drop, used = [], set(), []
        for n, pos in re.findall(r"#define (\w+)_Pos +(\d+)U", lines):
            mk = re.search(r"#define %s_Msk +\(0x([0-9A-F]+)U <<" % n, lines)
            w = bin(int(mk[1], 16)).count("1")
            if cands and not KEEP.fullmatch(n) and not any(lo == int(pos) and wd == w for lo, wd, _ in cands):
                drop.add(n); report.append("%s: bits %s+%d not in the manual, left out" % (n, pos, w))
            else:
                used.append((int(pos), w))
        body.append("/* %s */" % reg)
        for l in lines.rstrip("\n").split("\n"):
            if not any(re.search(r"\b%s(_|\b)" % n, l) for n in drop):
                body.append(l)
        for lo, w, name in sorted(set(cands)):
            if not name.endswith("x") and not any(lo < p + pw and p < lo + w for p, pw in used):
                n = "%s_%s" % (reg, name)
                if "#define %s_Pos" % n in "\n".join(body): continue
                body += ["#define %-39s %dU" % (n + "_Pos", lo),
                         "#define %-39s (0x%XU << %s_Pos)" % (n + "_Msk", (1 << w) - 1, n),
                         "#define %-39s %s_Msk" % (n, n)]
                used.append((lo, w))
        body.append("")
    out_fields.append("\n".join(body))

def new(t, brief, layout, prefix=None, src=None):
    """A block defined by the manual only: layout is [(member, offset, manual
    register or None)], a member can be an array."""
    prefix = prefix or t
    s = "/**\n * @brief   %s\n */\ntypedef struct {\n" % brief
    pos = res = 0
    for mem, off, rn in layout:
        if off > pos:
            n = (off - pos) // 4
            s += "       uint32_t  RESERVED%d%s;\n" % (res, "[%d]" % n if n > 1 else ""); res += 1
        ty = "DMA_CH_TypeDef" if mem.startswith("CH[") else "uint32_t"
        s += "  %s %s  %s;  /* 0x%02X */\n" % ("__IO" if ty == "uint32_t" else "    ", ty, mem, off)
        m = re.search(r"\[(\d+)\]", mem)
        pos = off + (int(m[1]) if m else 1) * (20 if ty != "uint32_t" else 4)
    out_types.append(s + "} %s_TypeDef;\n" % t)
    body = ["/*===========================================================================*/",
            "/* %-74s*/" % (t + " fields."),
            "/*===========================================================================*/\n"]
    for mem, off, rn in layout:
        if not rn: continue
        r = next(x for x in regs if x["name"] == rn)
        body.append("/* %s_%s */" % (prefix, mem.split("[")[0]))
        for lo, w, name in sorted(set(fields(r))):
            n = "%s_%s_%s" % (prefix, mem.split("[")[0], name)
            body += ["#define %-39s %dU" % (n + "_Pos", lo),
                     "#define %-39s (0x%XU << %s_Pos)" % (n + "_Msk", (1 << w) - 1, n),
                     "#define %-39s %s_Msk" % (n, n)]
        body.append("")
    out_fields.append("\n".join(body))

def simple(ch, strip):
    return [(re.sub(strip, "", r["name"]), int(r["offset"], 16), r["name"]) for r in regs if chapter(r) == ch and re.fullmatch(r"0x\w+", r["offset"] or "") and int(r["offset"], 16) < 0x400]

new("RCC", "Reset and clock control.", simple(3, r"^RCC_"))
new("PWR", "Power control.", [("CTLR", 0, "PWR_CTLR"), ("CSR", 4, "PWR_CSR")])
new("FLASH", "Embedded flash.", simple(46, r"^R32_(FLASH_|(?=BOOT_))"))
new("GPIO", "General purpose I/O.", [(n, o, None) for n, o in
    (("CFGLR", 0), ("CFGHR", 4), ("INDR", 8), ("OUTDR", 12), ("BSHR", 16), ("BCR", 20), ("LCKR", 24), ("SPEED", 28))])
# The manual gives PCFR1 the address of the first alternate function register,
# it is the one before: the vendor header agrees with the EXTICR addresses.
new("AFIO", "Alternate functions, two registers per port, and EXTI ports.",
    [("PCFR1", 0, "AFIO_PCFR1"), ("AFR[12]", 4, None), ("EXTICR[2]", 0x3C, None)])
new("EXTI", "External interrupts.", [(n, 4 * i, None) for i, n in enumerate(("INTENR", "EVENR", "RTENR", "FTENR", "SWIEVR", "INTFR"))])
new("DMA_CH", "DMA channel.", [("CFGR", 0, "DMAy_CFGRx"), ("CNTR", 4, None), ("PADDR", 8, None), ("MADDR", 12, None), ("M1ADDR", 16, None)])
new("DMA", "DMA controller.", [("INTFR", 0, None), ("INTFCR", 4, None), ("CH[8]", 8, None)])
new("DMAMUX", "DMA requests multiplexer, one byte for each channel.", [("CFGR[4]", 0, None)])
new("HSEM", "Hardware semaphores.", [("RX[32]", 0, None), ("RLRX[32]", 0x100, None),
    ("LSE", 0x200, None), ("CLR", 0x208, None), ("KEY", 0x20C, None), ("IER", 0x300, None), ("ISR", 0x308, None),
    ("ISM", 0x310, None), ("LSM", 0x318, None)])
new("IPC", "Inter-processor channels.", [("CTLR", 0, None), ("ISR", 4, None), ("ISM", 8, None), ("ENA", 0x10, None),
    ("STS", 0x14, None), ("SET", 0x18, None), ("CLR", 0x1C, None), ("MSG[4]", 0x20, None)])

IRQ = {2: "NMI"}
irqtable = """32 WWDG 33 EXTI15_8 34 FLASH 35 RCC 36 EXTI7_0 37 SPI1 38 DMA1_CHANNEL2 39 DMA1_CHANNEL3 40 DMA1_CHANNEL4
41 DMA1_CHANNEL5 42 DMA1_CHANNEL6 43 DMA1_CHANNEL7 44 DMA1_CHANNEL8 45 USART2 46 I2C1_EV 47 I2C1_ER 48 USART1 49 SPI2
50 SPI3 51 SPI4 52 I2C2_EV 53 I2C2_ER 54 USBPD 55 USBPD_WKUP 56 USBHS 57 DMA1_CHANNEL1 58 CAN1_SCE 59 CAN1_TX 60 CAN1_RX0
61 CAN1_RX1 62 USBSS 63 USBSS_LINK 64 USBHS_WKUP 65 USBSS_WKUP 66 RTC_ALARM 67 USBFS 68 USBFS_WKUP 69 ADC1_2 70 TIM1_BRK
71 TIM1_UP 72 TIM1_TRG_COM 73 TIM1_CC 74 TIM2 75 TIM3 76 TIM4 77 TIM5 78 I2C3_EV 79 I2C3_ER 80 I2C4_EV 81 I2C4_ER 82 QSPI1
83 SERDES 84 USART3 85 USART4 86 TIM8_BRK 87 TIM8_UP 88 TIM8_TRG_COM 89 TIM8_CC 90 TIM9 91 TIM10 92 TIM11 93 TIM12 94 FMC
95 SDMMC 96 LPTIM1 97 LPTIM2 98 USART5 99 USART6 100 TIM6 101 TIM7 102 DMA2_CHANNEL1 103 DMA2_CHANNEL2 104 DMA2_CHANNEL3
105 DMA2_CHANNEL4 106 DMA2_CHANNEL5 107 DMA2_CHANNEL6 108 DMA2_CHANNEL7 109 DMA2_CHANNEL8 110 ETH 111 ETH_WKUP 112 CAN2_SCE
113 CAN2_TX 114 CAN2_RX0 115 CAN2_RX1 116 USART7 117 USART8 118 I3C_EV 119 I3C_ER 120 DVP 121 ECDC 122 PIOC 123 SAI 124 LTDC
125 GPHA 127 DFSDM0 128 DFSDM1 131 SWPMI 134 QSPI2 135 SWPMI_WKUP 136 CAN3_SCE 137 CAN3_TX 138 CAN3_RX0 139 CAN3_RX1
140 LPTIM2_WKUP 141 LPTIM1_WKUP 142 I3C_WKUP 143 RTC 144 HSADC 145 UHSIF 146 RNG 147 SDIO 148 USART_WKUP
16 IPC_CH0 17 IPC_CH1 18 IPC_CH2 19 IPC_CH3 28 HSEM""".split()
irqs = sorted((int(a), b) for a, b in zip(irqtable[::2], irqtable[1::2]))

BASES = """TIM2 40000000 GPTM TIM3 40000400 GPTM TIM4 40000800 GPTM TIM5 40000C00 GPTM TIM6 40001000 BCTM TIM7 40001400 BCTM
USART6 40001800 USART USART7 40001C00 USART USART8 40002000 USART RTC 40002800 RTC WWDG 40002C00 WWDG IWDG 40003000 IWDG
SPI2 40003800 SPI SPI3 40003C00 SPI SPI4 40004000 SPI USART2 40004400 USART USART3 40004800 USART USART4 40004C00 USART
USART5 40005000 USART I2C1 40005400 I2C I2C2 40005800 I2C I2C3 40005C00 I2C CAN1 40006400 CAN CAN2 40006800 CAN PWR 40007000 PWR
DAC 40007400 DAC CAN3 40007800 CAN AFIO 40010000 AFIO EXTI 40010400 EXTI GPIOA 40010800 GPIO GPIOB 40010C00 GPIO
GPIOC 40011000 GPIO GPIOD 40011400 GPIO GPIOE 40011800 GPIO GPIOF 40011C00 GPIO ADC1 40012400 ADC ADC2 40012800 ADC
TIM1 40012C00 ADTM SPI1 40013000 SPI TIM8 40013400 ADTM USART1 40013800 USART TIM12 40013C00 GPTM I2C4 40014000 I2C
TIM9 40014C00 GPTM TIM10 40015000 GPTM TIM11 40015400 GPTM DMA1 40020000 DMA DMA2 40020400 DMA DMAMUX 40020800 DMAMUX
RCC 40021000 RCC FLASH 40022000 FLASH CRC 40023000 CRC RNG 40023C00 RNG ETH 40028000 ETH HSEM E000C000 HSEM IPC E000D000 IPC""".split()
bases = list(zip(BASES[::3], BASES[1::3], BASES[2::3]))

lic = v407[:v407.index("/**")]
h = lic + """/**
 * @file    WCH/ch32h417.h
 * @brief   Device file for the WCH CH32H417.
 * @note    Generated by tools/wch/gen_ch32h417_header.py from the register
 *          tables of the CH32H417 reference manual V1.8. The blocks shared
 *          with the CH32V407 use the names of its device file, whose
 *          register data derives from ch32-data
 *          (https://github.com/ch32-rs/ch32-data), Copyright (c) 2023
 *          Andelf, used under the Apache License 2.0. Change the generator
 *          and regenerate, do not edit by hand.
 * @note    The core peripherals, PFIC and SysTick, are defined by the
 *          RISCV-QINGKE kernel port.
 *
 * @defgroup CMSIS_CH32H417 CH32H417 Device File
 * @ingroup CMSIS_DEVICE
 * @{
 */

#ifndef CH32H417_H
#define CH32H417_H

"""
h += v407[v407.index("#include <stdint.h>"):v407.index("/**\n * @name    Interrupt numbers")]
h += "/**\n * @name    Interrupt numbers\n * @{\n */\n" + "".join("#define %-39s %dU\n" % (n + "_IRQn", i) for i, n in irqs) + "/** @} */\n\n"
sec = "/*===========================================================================*/\n/* %-74s*/\n/*===========================================================================*/\n\n"
# The channel type comes before the controller type.
h += sec % "Peripheral registers." + "\n".join(out_types) + "\n"
h += sec % "Peripherals." + "".join("#define %-39s 0x%sU\n" % (n + "_BASE", a) for n, a, _ in bases) + "\n"
h += "".join("#define %-39s ((%s_TypeDef *)%s_BASE)\n" % (n, t, n) for n, _, t in bases) + "\n"
h += sec % "Electronic signature." + "#define %-39s 0x1FFFF7E0U\n#define %-39s 0x1FFFF7E8U\n\n" % ("FLASHSIZE_BASE", "UID_BASE")
h += sec % "Register fields." + "\n".join(out_fields)
h += """/* DMA_INTFR and DMA_INTFCR, by channel index.*/
""" + "".join("#define DMA_INTFR_%s_Pos(n)%s (%dU + ((n) * 4U))\n#define DMA_INTFR_%s_Msk(n)%s (0x1U << DMA_INTFR_%s_Pos(n))\n" % (f, " " * (21 - len(f)), i, f, " " * (21 - len(f)), f) for i, f in enumerate(("GIF", "TCIF", "HTIF", "TEIF")))
h += "\n#endif /* CH32H417_H */\n\n/** @} */\n"
open(sys.argv[3], "w", encoding="utf-8", newline="\n").write(h)
print("\n".join(report))
