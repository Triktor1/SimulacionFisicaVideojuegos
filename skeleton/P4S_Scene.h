#pragma once
#include "EmptyScene.h"
#include "Particle.h"
#include "GravityForceGenerator.h"
#include "AnchoredSpringFG.h"

class P4S_Scene :
	public EmptyScene
{
public:
	explicit P4S_Scene(std::string name) : EmptyScene(std::move(name)) {};

	void init() override;
	void cleanup() override;
	void update(double dt) override;
	void keyPress(unsigned char key, const physx::PxTransform& camera) override;
private:
	std::vector<Particle*> particles;
	std::vector<ForceGenerator*> generators;
	GravityForceGenerator* gfg;

	void createSlinky(Vector3D pos, Vector3D distPerParticle, float numParticles = 5);
};

