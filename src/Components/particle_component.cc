#include "particle_component.hh"

void* Particle::operator new(std::size_t bytes) {
	if (buffer == nullptr)
		buffer = new char[sizeof(Particle)];
	return buffer;
}

void Particle::operator delete(void* ptr, std::size_t bytes) {
	delete[] buffer;
	buffer = nullptr;
}
