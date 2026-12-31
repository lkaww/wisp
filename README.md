# wisp
A small compiling language. Supports inline assembly. Currently only for linux.

## How to build

### Requiremets:

* clang
* GNU Make
* fasm (see Usage)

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
println "proto";
println "is";
println "working";
```

This example in tests/example.wp

## Documentation
Current documentation in doc.md