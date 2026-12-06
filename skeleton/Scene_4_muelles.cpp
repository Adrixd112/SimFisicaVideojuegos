#include "Scene_4_muelles.h"
#include "SpringForceGenerator.h"
void Scene_4_muelles::init()
{
	addParticleSystem("1");



	auto p1 = GenerateBetterParticlePrefab_INFMass<BetterParticle<void>>(Vector3D::Zero);

	auto p2 = GenerateBetterParticlePrefab<BetterParticle<void>>({0,-50,0}, 10);

	GetParticleSystem("1")->addForceGenerator(std::make_shared<SpringForceGenerator>(100, 10, GetParticleSystem("1")->addParticleGetPos(p1), GetParticleSystem("1")->addParticleGetPos(p2)));
}
