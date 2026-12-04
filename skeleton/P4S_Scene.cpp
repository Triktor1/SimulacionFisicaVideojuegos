#include "P4S_Scene.h"

void P4S_Scene::init() {

	//generators.push_back(new AnchoredSpringFG(30, 30, Vector3D(0, 70, 0)));
	//particles.back()->addForceGenerator(generators.back());

	createSlinky(Vector3D(30, 50, 0), Vector3D(0, -10, 0));
	particles.push_back(new Particle(Vector3D(0, 60, 0), Vector3D()));

	gfg = new GravityForceGenerator(Vector3D(0, -9.81, 0));
	generators.push_back(gfg);


	for (auto it = particles.begin(); it != particles.end(); ++it) {
		if (it != particles.begin())
			(*it)->addForceGenerator(gfg);
	}
}

void P4S_Scene::update(double dt) {
	for (Particle* e : particles) {
		e->semiImplicitEuler(dt);
	}
	for (ForceGenerator* f : generators) {
		f->updateTime(dt);
	}
}

void P4S_Scene::cleanup() {
	for (auto& p : particles) {
		delete p;
	}
	for (auto& f : generators) {
		delete f;
	}
}

void P4S_Scene::keyPress(unsigned char key, const physx::PxTransform& camera) {
	switch (key) {

	}
}

void P4S_Scene::createSlinky(Vector3D pos, Vector3D distPerParticle, float numParticles) {
	particles.push_back(new Particle(pos, Vector3D(0, 0, 0)));
	for (int i = 1; i < numParticles; i++) {
		generators.push_back(new SpringForceGenerator(3, distPerParticle.magnitude(), particles.back()));
		particles.push_back(new Particle(pos + distPerParticle * i, Vector3D(0, 0, 0)));
		particles.back()->addForceGenerator(generators.back());
	}
}