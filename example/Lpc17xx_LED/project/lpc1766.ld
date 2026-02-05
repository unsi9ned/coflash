
MEMORY 
{ 
        FLASH (rx) : ORIGIN = 0x00000000, LENGTH = 0x40000 
        SRAM (rwx) : ORIGIN = 0x10000000, LENGTH = 0x8000 
        SRAM2(rwx) : ORIGIN = 0x20000000, LENGTH = 0x8000 
} 

_estack = 0x10006000;

/* Section Definitions */ 
SECTIONS 
{ 
        .text : 
        { 
                KEEP(*(.isr_vector .isr_vector.*)) 
                *(.text .text.*) 
                *(.rodata .rodata*) 
                _etext = .;
                _sidata = .;  
        } > FLASH 

        .data : AT (_etext) 
        { 
                _sdata = .; 
                *(.data .data.*) 
                . = ALIGN(4); 
                _edata = . ;
        } > SRAM 

        /* .bss section which is used for uninitialized data */ 
        .bss (NOLOAD) : 
        { 
                _sbss = . ; 
                *(.bss .bss.*) 
                *(COMMON) 
                . = ALIGN(4); 
                _ebss = . ; 
        } > SRAM 


        . = ALIGN(4); 
        _end = . ; 
} 