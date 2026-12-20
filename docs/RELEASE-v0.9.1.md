# Tk v0.9.1 release notes

Tk v0.9.1 establishes the core-runtime implementation contract and performance
baseline methodology. It deliberately does not advertise unimplemented APIs.

Run the regression suite:

```sh
make
make test
make test-native
make benchmark-core
```

The benchmark target uses only currently supported Tk programs. Array,
allocator, hash-map, file-I/O, compiler-front-end and peak-memory benchmarks
will be added alongside the corresponding implementations.
