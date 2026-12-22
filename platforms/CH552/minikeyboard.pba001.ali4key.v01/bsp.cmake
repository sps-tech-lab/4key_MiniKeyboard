# @Board: 4-key CH552G macro keyboard (AliExpress)

set(CH55X_MCU        CH552    CACHE STRING "WCH MCU model")
set(F_CPU            24000000 CACHE STRING "System clock in Hz (24 MHz needs 5 V supply)")
set(USER_USB_RAM     148      CACHE STRING "XRAM bytes reserved at 0x0000 for USB endpoint buffers")

# CH552: 16 KB flash, top 2 KB is the bootloader (0x3800); 1 KB XRAM; 256 B IRAM
set(CH55X_CODE_SIZE  14336)
set(CH55X_XRAM_TOTAL 1024)
set(CH55X_IRAM_SIZE  256)
math(EXPR CH55X_XRAM_SIZE "${CH55X_XRAM_TOTAL} - ${USER_USB_RAM}")

target_compile_definitions(firmware PRIVATE
  ${CH55X_MCU}
  F_CPU=${F_CPU}L
  USER_USB_RAM=${USER_USB_RAM}
)

target_link_options(firmware PRIVATE
  --code-size ${CH55X_CODE_SIZE}
  --iram-size ${CH55X_IRAM_SIZE}
  --xram-loc  ${USER_USB_RAM}
  --xram-size ${CH55X_XRAM_SIZE}
  --out-fmt-ihx
)
