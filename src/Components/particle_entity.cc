#include "particle_entity.hh"

//size of allocables particles
static const int POOL_SIZE = 5000;
//size of particles
static const int CHUNK_SIZE = sizeof(Particle);
//buffer storing particles
static char buffer[POOL_SIZE * CHUNK_SIZE];
//occupied particles list
static bool occupied[POOL_SIZE];

void Particle::Update() {
    //sanity check
    if (!active)
        return;

    //update the position according to the velocity
    PositionComponent* position = static_cast<PositionComponent*>(getComponent("Position"));
    position->setPosition(position->getX() + velocity.x, position->getY() + velocity.y);

    //drag simulation
    velocity.x *= 0.99f;
    velocity.y *= 0.99f;

    //gravity simulation
    velocity.y -= gravity;

    //increase the timer
    timer++;
    //if the time is exceeded, deactivate the particle
    if (timer >= 120)
        active = false;
}

void Particle::Draw() {
    //sanity check
    if (!active)
        return;

    //call the render component's draw
    RenderComponent* render = static_cast<RenderComponent*>(getComponent("Render"));
    render->Draw();
}

void* Particle::operator new(std::size_t bytes) {
    //iterate the pool searching an unoccupied space
    for (int i = 0; i < POOL_SIZE; ++i) {
        if (!occupied[i]) {
            //when an unnocupied space is found, claim it
            void* address = buffer + i * sizeof(Particle);
            std::cout << "Using memory slot " << i << std::endl;
            occupied[i] = true;
            return address;
        }
    }

    //if an unnocupied space wasnt found, abort the system
    std::cout << "Error, memory pool exhausted!" << std::endl;
    std::abort();
}

void Particle::operator delete(void* ptr, std::size_t bytes) {
    //get the addres of the given pointer
    char* address = static_cast<char*>(ptr);

    //find its index
    int index = (address - buffer) / sizeof(Particle);
    std::cout << "Memory slot " << index << " is free" << std::endl;

    //free the space on the index
    occupied[index] = false;
}