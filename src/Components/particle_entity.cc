#include "particle_entity.hh"

void* Particle::operator new(std::size_t bytes) {
    for (int i = 0; i < POOL_SIZE; ++i) {
        if (!occupied[i]) {
            void* address = buffer + i * sizeof(Particle);
            std::cout << "Using memory slot " << i << std::endl;
            occupied[i] = true;
            return address;
        }
    }

    std::cout << "Error, memory pool exhausted!" << std::endl;

    std::abort();
}

void Particle::operator delete(void* ptr, std::size_t bytes) {
    char* address = static_cast<char*>(ptr);

    int index = (address - buffer) / sizeof(Particle);
    std::cout << "Memory slot " << index << " is free" << std::endl;

    occupied[index] = false;
}
