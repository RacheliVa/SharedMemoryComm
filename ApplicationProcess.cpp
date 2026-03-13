#include "ApplicationProcess.h"
#include <iostream>
#include <thread>
#include <chrono>

ApplicationProcess::ApplicationProcess(int pid, int size, KernelMemory* km, std::mutex* m)
{
    processId = pid;
    requestedBufferSize = size;
    kernelMemory = km;
    registryMutex = m;
}

void ApplicationProcess::run()
{
    int mySlot = -1;

    while(mySlot == -1)
    {
        std::lock_guard<std::mutex> lock(*registryMutex);

        for(int i=0;i<MAX_PROCESSES;i++)
        {
            if(kernelMemory->registry[i].status == FREE)
            {
                kernelMemory->registry[i].processId = processId;
                kernelMemory->registry[i].bufferSize = requestedBufferSize;
                kernelMemory->registry[i].status = PENDING;
                mySlot = i;

                std::cout << "[Process " << processId
                          << "] Registered (PENDING)"
                          << std::endl;
                break;
            }
        }
    }

    while(true)
    {
        std::lock_guard<std::mutex> lock(*registryMutex);

        if(kernelMemory->registry[mySlot].status == ACTIVE)
        {
            int offset = kernelMemory->registry[mySlot].baseOffset;
            std::cout << "[Process " << processId
                      << "] Received memory offset "
                      << offset
                      << std::endl;
            break;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}