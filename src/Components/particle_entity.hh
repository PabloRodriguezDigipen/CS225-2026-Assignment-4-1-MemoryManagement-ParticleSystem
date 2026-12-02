#pragma once
#include <AEEngine.h>
#include "../framework/entity.hh"
#include "position_component.hh"
#include "render_component.hh"

class Particle : public Entity {
protected:
	AEVec2 velocity = AEVec2(0.f, 0.f);
	float gravity = .3f;

	int timer = 30;

public:
	Particle(float x_, float y_) : velocity(x_, y_) { active = true; timer = 30; };

	static void* operator new(std::size_t bytes);
	static void operator delete(void* ptr, std::size_t bytes);

	void Update() override;
	virtual void Draw() override;
};
