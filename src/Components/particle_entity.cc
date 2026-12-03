#include "particle_entity.hh"

static const int POOL_SIZE = 5000;
static const int CHUNK_SIZE = sizeof(Particle);
static char buffer[POOL_SIZE * CHUNK_SIZE];
static bool occupied[POOL_SIZE];

void Particle::Update() {
    PositionComponent* position = static_cast<PositionComponent*>(getComponent("Position"));
    position->setPosition(position->getX() + velocity.x, position->getY() + velocity.y);

    velocity.x *= 0.99f;
    velocity.y *= 0.99f;

    velocity.y -= gravity;

    timer++;
    if (timer >= 120)
        active = false;
}

void Particle::Draw() {
    RenderComponent* render = static_cast<RenderComponent*>(getComponent("Render"));
    render->Draw();
}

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

    if (index < 0 || index >= POOL_SIZE) {
        std::cout << "ERROR: Invalid memory address!" << std::endl;
        return;
    }

    if (!occupied[index]) {
        std::cout << "ERROR: Slot already free! " << index << std::endl;
        return;
    }

    std::cout << "Memory slot " << index << " is free" << std::endl;
    occupied[index] = false;
}