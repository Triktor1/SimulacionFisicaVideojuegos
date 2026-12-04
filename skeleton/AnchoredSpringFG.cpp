#include "AnchoredSpringFG.h"
#include "Particle.h"

AnchoredSpringFG::AnchoredSpringFG(float k, float original_length, Vector3D anchorPos) 
: SpringForceGenerator(k, original_length, nullptr) {
	other = new Particle(anchorPos, Vector3(0, 0, 0));
	other->setVisible(false);
}

AnchoredSpringFG::~AnchoredSpringFG() {
	delete other;
}