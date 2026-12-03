#pragma once
#include <AEEngine.h>
#include "../framework/entity.hh"
#include "position_component.hh"
#include "render_component.hh"

class Particle : public Entity {
protected:
	//velocity of the particle
	AEVec2 velocity = AEVec2(0.f, 0.f);
	//gravitational effect on the particle
	float gravity = .2f;

	//timer untill the particle dies
	int timer = 0;

public:
	//particle constructor
	Particle(float x_, float y_) : velocity(x_, y_) { active = true; };

	//update and draw
	void Update() override;
	virtual void Draw() override;

	//overriden new and delete operators
	static void* operator new(std::size_t bytes);
	static void operator delete(void* ptr, std::size_t bytes);
};
