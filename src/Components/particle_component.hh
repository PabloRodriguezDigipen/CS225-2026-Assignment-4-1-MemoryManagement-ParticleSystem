#pragma once
#include "../framework/component.hh"

static char* buffer = nullptr;

class Particle : public Component {
protected:

public:
	static void* operator new(std::size_t bytes);
	static void operator delete(void* ptr, std::size_t bytes);

};
