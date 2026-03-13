#pragma once
#include <cstdint>
#include "RegistryEntry.h"

const int MEMORY_SIZE = 10240;
const int MAX_PROCESSES = 10;

class KernelMemory
{
public:
    uint8_t memory[MEMORY_SIZE];
    RegistryEntry* registry;

    KernelMemory();
    void printRegistry();

};