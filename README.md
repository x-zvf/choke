# choke

A simple utility to slow down pipes.
This is useful for testing incremental parsers.

## Building

A static linux x86\_64 binary is available as a release,
otherwise simply `cc choke.c`

## Usage
```
Usage: cat foo | choke [OPTIONS] | someprog
OPTIONS:
    -s <int>
        Read Size in bytes
        Default: 1
    -d <int>
        delay between writes, in ms
        Default: 0
    -j <int>
        Jitter the size by +- bytes
        Default: 0
    -J <int>
        Jitter the delay by +- ms
        Default: 0
    -h
        Print this help to stdout and exit with 0
```

## License
MIT, see LICENSE.
Vendored flag.h from tsoding, also licensed MIT

