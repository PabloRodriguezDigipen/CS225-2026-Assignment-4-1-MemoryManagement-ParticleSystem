#pragma once
#include "../framework/entity.hh"

class Particle : public Entity {
protected:
	float x, y;

public:
	Particle(float x_, float y_) : x(x_), y(y_) {};

	static void* operator new(std::size_t bytes);
	static void operator delete(void* ptr, std::size_t bytes);

	void Update() override {};

	virtual void Draw() override {};
};

static const int POOL_SIZE = 100;
static const int CHUNK_SIZE = sizeof(Particle);
static char buffer[POOL_SIZE * CHUNK_SIZE];
static bool occupied[POOL_SIZE];
