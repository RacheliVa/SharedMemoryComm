
#pragma once
#include <cstdint>
#include "KernelMemory.h"
#include <iostream>

KernelMemory::KernelMemory()
{
    registry = reinterpret_cast<RegistryEntry*>(memory);
    for(int i=0;i<MAX_PROCESSES;i++)
    {
        registry[i].status = FREE;
        registry[i].processId = -1;
        registry[i].baseOffset = -1;
        registry[i].bufferSize = 0;
    }
}

void KernelMemory::printRegistry() {
    std::cout << "\n=== Registry Table ===\n";
    std::cout << "PID\tStatus\tBaseOffset\tBufferSize\n";
    for(int i = 0; i < MAX_PROCESSES; i++)
    {
        std::string statusStr;
        switch(registry[i].status)
        {
            case FREE: statusStr = "FREE"; break;
            case PENDING: statusStr = "PENDING"; break;
            case ACTIVE: statusStr = "ACTIVE"; break;
        }
        std::cout << registry[i].processId << "\t"
                  << statusStr << "\t"
                  << registry[i].baseOffset << "\t\t"
                  << registry[i].bufferSize << "\n";
    }
}
