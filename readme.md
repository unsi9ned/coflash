## CoFlash - Cortex-M Flash Programmer

**📦 Версия: 1.4.10**  

**Cortex-M Flash Programmer (coflash)** - инструмент для программирования микроконтроллеров семейства Cortex-M через различные отладочные адаптеры. Данный проект - это продолжение поддержки последней официальной версии программы **&copy; CooCox CoFlash - 1.4.9 (2009 - 2016)**

![CoFlash 1.4.10](./img/coflash-1.4.10.PNG)

### 🚀 Возможности
---
- **Поддержка множества адаптеров:** CMSIS-DAP, ST-Link, CoLinkEx и другие
- **Широкая поддержка устройств:** 1400+ микроконтроллеров от различных производителей
- **Базовые операции:** программирование, стирание, верификация, проверка пустоты
- **Командный интерфейс:** удобная работа через командную строку
- **Автоматизация:** возможность использования в скриптах и CI/CD

### 📋 Поддерживаемые адаптеры
---
**CMSIS-DAP**, ColinkEx, Colink, Nulink, Olimex-OpenOCD, Stellaris-ICDI, KT-Link, NGX-USB-JTAG, picoJTAG, JTAGkey, OpenJTAG, e-Link32, ST-Link, CoiNel-CoLinkEx, CoiNel-USB-JTAG, ARLinkEx

### 🎯 Поддерживаемые устройства
---
- **ARM:** Cortex-M0, Cortex-M0Plus, Cortex-M3, Cortex-M4
- **ST Microelectronics:** STM32F0/F1/F2/F3/F4/L0/L1/L4 (600+ моделей)
- **NXP:** LPC1100/1200/1300/1700/4300 серии
- **Nuvoton:** M0/M4 серии, NUC100-500 серии
- **Microchip:** ATSAMD21
- **Nordic:** NRF52832
- **Holtek:** HT32 серии
- **TI:** LM3S серии
- **Toshiba:** TMPM серии
- **Spansion:** MB9BF серии
- **Freescale:** Kinetis L/K серии
- **Energy Micro:** EFM32 серии

*(Полный список поддерживаемых устройств см. в выводе `coflash --help`)*

### 🆕 Что нового:
---
Добавлены алгоритмы программирования для микроконтроллеров:
- ATSAMD21G18, 
- NRF52832