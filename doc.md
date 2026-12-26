# Documentation

## List
* 1. Attributes

## 1. Attributes

### Assembler attributes:
* [code] - write assembler code in section .text
* [data] - write assembler code in section .data

Attributes are written at the beginning of the line. The assembler code after the attribute must be written in "":

```wp
[data] "example db 'attribute example', 10";

[code] "mov rsi, example";
[code] "mov rdx, 18";
[code] "call my_func";
```

IMPORTANT: the compiler creates assembler initialization itself. It does not need to be written in attributes.