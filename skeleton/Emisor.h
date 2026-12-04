#pragma once
#include "ParticleSystem.h"
#include <random>
#include <numeric>

enum Distribution {
	UNIFORM,
	NORMAL
};

class Emissor
{
public:
	Emissor(ParticleSystem* ps, ParticleType type, Vector3D pos, Vector3D dir,
		float minVel = 1.0f, float maxVel = 2.0f, float minScale = 1.0f, float maxScale = 3.0f,
		float freq = 1.0f, float lifeTime = 5.0f,
		Vector4 color = Vector4(1, 1, 1, 1));

	void update(float dt);

	//Setters. 
	void setDistribution(Distribution);
	void setPos(Vector3 p) { pos = p; }
	void setDir(Vector3 d) { dir = d; }
	void setColor(Vector4 c) { color = c; }
	void setFreq(float f) { freq = f; }
	void setLifeTime(float l) { lifeTime = l; }
	void setLifeTimeInterval(float t) { lifeTimeInterval = t; }
	void setMinScale(float s) { minScale = s; }
	void setMaxScale(float s) { maxScale = s; }
	void setMinVel(float s) { minVel = s; }
	void setMaxVel(float s) { maxVel = s; }
	void setActive(bool a) { active = a; }
	void setRandomColors(bool r) { randomColor = r; interpolatedColor = false; }
	void setInterpolatedColors(bool i, Vector4 c1 = Vector4(1, 1, 1, 1), Vector4 c2 = Vector4(0, 0, 0, 1));
	void setReduceScale(bool r) { reduceScale = r; }
	void setGeneratorsActive(bool a);

	//Getters
	virtual Particle* getNewParticle(ParticleType) = 0;
	Vector3 getPos() const { return pos; }
	Vector3 getDir() const { return dir; }
	Vector4 getColor() const { return color; }
	std::pair<Vector4, Vector4> getInterpolatedColors() const { return std::make_pair(interpolatedColor1, interpolatedColor2); }
	Vector4 getActualInterpolatedColor(float proportion);
	float getFreq() const { return freq; }
	float getLifeTime() const { return lifeTime; }
	float getLifeTimeInterval() const { return lifeTimeInterval; }
	float getMinScale() const { return minScale; }
	float getMaxScale() const { return maxScale; }
	float getMinVel() const { return minVel; }
	float getMaxVel() const { return maxVel; }
	bool getActive() const { return active; };
	bool getRandomColors() { return randomColor; };
	bool getInterpolatingColors() { return interpolatedColor; };
	bool getReduceScale() const { return reduceScale; }

	void addGenerator(ForceGenerator*);

protected:
	ParticleSystem* partSystem;
	std::mt19937 m_engine;
	float freq;
	float lifeTime;
	float minVel, maxVel;
	float normalMean, normalStddev;
	float minScale, maxScale;

	//La anchura del intervalo de tiempo de vida de las partículas, con su centro siendo lifeTime
	float lifeTimeInterval = 500.0f;

	Vector3D pos, dir, gravity;
	Vector4 color;
	Vector4 interpolatedColor1, interpolatedColor2;

	bool active, randomColor, interpolatedColor, reduceScale;

	ParticleType type = ParticleType::PARTICLE;
	Distribution dist = UNIFORM;

	std::normal_distribution<float> normalDist;
	std::uniform_real_distribution<float> uniformDist;

	float newFloat(float, float);

private:
	float timeToEmit = 0.0f;

	void applyDistribution(float, float);
	std::vector<ForceGenerator*> generators;
};