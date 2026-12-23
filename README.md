# wisp
A small compiling language. Currently only for linux.

## How to build
Requiremets:

clang
GNU Make

Then run:
```
git clone https://github.com/lkaww/wisp.git
cd wisp
make
```

## Usage
For using, you need download nasm.

```
./wisp <input> <output>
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
