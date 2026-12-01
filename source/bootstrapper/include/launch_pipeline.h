/* Copyright (C) 2026 BombaHen / LightningMods */
#pragma once

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Launch the owned util and daemon dependency chain. */
int bootstrap_launch_services(uint32_t firmware_version);

#ifdef __cplusplus
}
#endif
