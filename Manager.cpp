#include "Manager.h"
#include <iostream>
#include <thread>
#include <chrono>

extern bool managerDone;

Manager::Manager(KernelMemory* km, std::mutex* m)
{
    kernelMemory = km;
    registryMutex = m;
    nextFreeOffset = sizeof(RegistryEntry) * MAX_PROCESSES;
}

void Manager::run()
{
    while(!managerDone)
    {
        {
            std::lock_guard<std::mutex> lock(*registryMutex);

            for(int i=0;i<MAX_PROCESSES;i++)
            {
                if(kernelMemory->registry[i].status == PENDING)
                {
                    kernelMemory->registry[i].baseOffset = nextFreeOffset;
                    nextFreeOffset += kernelMemory->registry[i].bufferSize;
                    kernelMemory->registry[i].status = ACTIVE;

                    std::cout << "[Manager] Allocated memory for process "
                              << kernelMemory->registry[i].processId
                              << " at offset "
                              << kernelMemory->registry[i].baseOffset
                              << std::endl;
                }
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}