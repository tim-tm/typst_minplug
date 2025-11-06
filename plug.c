#include <stddef.h>
#include <stdint.h>
#define PROTOCOL_FUNCTION __attribute__((import_module("typst_env"))) extern

PROTOCOL_FUNCTION void
wasm_minimal_protocol_send_result_to_host(const uint8_t *ptr, size_t len);
PROTOCOL_FUNCTION void wasm_minimal_protocol_write_args_to_buffer(uint8_t *ptr);

// NOTE: from https://www.strudel.org.uk/itoa/
char *itoa(int val, int base) {
    static char buf[32] = {0};

    int i = 30;
    for (; val && i; --i, val /= base)
        buf[i] = "0123456789abcdef"[val % base];

    return &buf[i + 1];
}

int32_t hello(void) {
    const char message[] = "Hello from wasm!!!";
    const size_t length = sizeof(message);
    wasm_minimal_protocol_send_result_to_host((const uint8_t *)message,
                                              length - 1);
    return 0;
}

int32_t double_it(size_t arg_len) {
    const size_t result_len = arg_len * 2;
    uint8_t result[result_len];
    wasm_minimal_protocol_write_args_to_buffer(result);
    for (size_t i = 0; i < arg_len; ++i) {
        result[arg_len + i] = result[i];
    }
    wasm_minimal_protocol_send_result_to_host(result, result_len);
    return 0;
}

// NOTE: from https://theartincode.stanis.me/008-djb2/
int32_t djb2(size_t arg_len) {
    uint8_t input[arg_len];
    wasm_minimal_protocol_write_args_to_buffer(input);

    unsigned long hash = 5381;
    for (size_t i = 0; i < arg_len; ++i) {
        hash = ((hash << 5) + hash) + input[i];
    }

    char *result = itoa(hash, 10);
    wasm_minimal_protocol_send_result_to_host((const uint8_t *)result,
                                              sizeof(char) * 32);
    return 0;
}
