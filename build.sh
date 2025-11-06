#!/usr/bin/env bash

set -xe

clang --target=wasm32 \
	  --no-standard-libraries \
	  -Wl,--export-all \
	  -Wl,--allow-undefined \
	  -Wl,--no-entry \
	  -o plug.wasm plug.c && \
	typst compile plug.typ
