#include "SpringForceGenerator.h"
#include "Particle.h"

SpringForceGenerator::SpringForceGenerator(float k, float original_length, Particle* other)
: k(k), original_length(original_length), other(other) {

}

void SpringForceGenerator::updateForce(Particle* particle, double dt) {
	Vector3D dir = other->getPos() - particle->getPos();
	Vector3D force;

	const float length = dir.magnitude();
	const float dtx = length - original_length;

	force = dir * dtx * k;
	particle->addForce(force);
}