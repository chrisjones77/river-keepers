# Native qualification recipes

C route is BLOCKED: no installed Quantum C environment found. Do not mistake
host binaries for ICON executables. Supply your own permitted compiler image,
then use upstream headless CLI procedure from repository root:

```
icon-cli serve --socket /tmp/plant-cc.sock --rom ROM --hd IMAGE-WITH-CC
icon-ci --socket /tmp/plant-cc.sock script icon/wrbg-plant/probes/build.txt
```

The script creates only an in-memory floppy and guest working directory. It does
not save/overwrite the original disk image. Record exact compiler version, OS,
program size and SHA256; capture screen and transcript. Only after hello passes,
qualify the generated C game and then the monochrome framebuffer probe.
`graphics.c` uses Quantum's special `@` far-memory operator; it is not C89 and
must never be included in host builds. No function-key or graphics SDK contract
is invented. The host raster renderer is not yet connected to this probe.

The separate installed Pascal route is documented in the main README. It is an
interpreter execution path, not proof of Quantum C compilation.
