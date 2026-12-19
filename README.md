# wisp
A small compiling language. Created with Flex and Bison(GNU). Currently only for linux.

## How to build
You need to download Flex, Bison and C compiler. Then run the following commands:
```
bison -d -o y.tab.c parser.y
flex lexer.l
<YOUR COMPILER NAME> y.tab.c lex.yy.c
```
Or:
```
chmod +x bld.sh
./bld.sh
```

## Usage
For using, you need download nasm.

```
./wisp <script name> <outfile name>
```

## Example

Script code:
```
out < "proto";
out < "is";
out < "working";
```

This example in tests/out.wp

Console:
```
./wisp tests/out.wp out
./out

proto
is
working
```
