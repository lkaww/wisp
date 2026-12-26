# wisp
A small compiling language. Currently only for linux.

## How to build

### Requiremets:

0. clang
1. GNU Make
2. fasm (see Usage)

Run:
```
git clone https://github.com/lkaww/wisp.git
cd wisp
make
```

## Usage
For using, you need download fasm archive, and unpack it. In release, fasm already installed.

```wp
./wisp <input> <output>
```

## Example

```wp
out < "proto";
out < "is";
out < "working";
```

This example in tests/out.wp