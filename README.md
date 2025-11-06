# minplug

Really simple example of using C to write
[typst plugins](https://typst.app/docs/reference/foundations/plugin/)
using the [wasm-minimal-protocol](https://github.com/astrale-sharp/wasm-minimal-protocol).

No emscripten required!
Requirements:
- clang
- typst compiler

## Testing
You can run the following commands to compile `plug.c` and `plug.typ`:
```bash
clang --target=wasm32 --no-standard-libraries -Wl,--export-all -Wl,--allow-undefined -Wl,--no-entry -o plug.wasm plug.c
```

```bash
typst compile plug.typ
```

You may also find the commands inside of `build.sh`.
