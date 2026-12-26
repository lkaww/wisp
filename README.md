# wisp
A small compiling language. Currently only for linux.

## How to build
Requiremets:

*clang,
*GNU Make,
*fasm (see Usage)

Then run:
```
git clone https://github.com/lkaww/wisp.git
cd wisp
make
```

## Usage
For using, you need download fasm archive, and unpack it. In release, fasm already installed.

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