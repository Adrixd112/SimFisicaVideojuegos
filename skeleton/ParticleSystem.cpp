#include "ParticleSystem.h"
#include "BetterParticle.h"

ParticleSystem::ParticleSystem() :active(true), forceGeneratorsActive(true)
{
	for (int i = 0; i < STATIC_MAX_PARTICLE_COUNT;i++) {
		particles[i] = nullptr;
		emptySpaces.push(STATIC_MAX_PARTICLE_COUNT - i - 1);
	}
	for (int i = 0; i < STATIC_MAX_FORCEGEN_COUNT;i++) {
		generalForceGenerators[i] = nullptr;
		emptyForceGeneratorSpaces.push(STATIC_MAX_FORCEGEN_COUNT - i - 1);
	}

}

ParticleSystem::~ParticleSystem()
{
	for (int i = 0; i < STATIC_MAX_PARTICLE_COUNT;i++) {
		delete particles[i];
	}
	
}

BetterParticle<void>* ParticleSystem::addParticle(const Vector3D& pos, const Vector3D& v,  float deathCountdown, double damping, double w)
{
	if (emptySpaces.empty())	return nullptr;
	int posInParticleArray = emptySpaces.top();emptySpaces.pop();
	particles[posInParticleArray] = new BetterParticle<void>(pos, v, deathCountdown, damping, w);
	specificForceGenerators[posInParticleArray].clear();
	return static_cast<BetterParticle<void>*>(particles[posInParticleArray]);
}

BetterParticle<void>* ParticleSystem::addParticle(const Vector3D& pos, int& posInArray, const Vector3D& v, float deathCountdown, double damping, double w)
{
	if (emptySpaces.empty())	return nullptr;
	int posInParticleArray = emptySpaces.top();emptySpaces.pop();
	particles[posInParticleArray] = new BetterParticle<void>(pos, v, deathCountdown, damping, w);
	specificForceGenerators[posInParticleArray].clear();
	posInArray = posInParticleArray;
	return static_cast<BetterParticle<void>*>(particles[posInParticleArray]);
}

std::shared_ptr<ForceGenerator> ParticleSystem::addForceGenerator(std::shared_ptr<ForceGenerator> fg)
{
	if (emptyForceGeneratorSpaces.empty())	return nullptr;
	int posInForceGenArray = emptyForceGeneratorSpaces.top();emptyForceGeneratorSpaces.pop();
	generalForceGenerators[posInForceGenArray] = fg;
	return fg;
}

std::shared_ptr<ForceGenerator> ParticleSystem::addForceGeneratorToParticleID(std::shared_ptr<ForceGenerator> fg, const int id, bool canBeAddedTwice)
{
	assert(id >= 0 && id<STATIC_MAX_PARTICLE_COUNT);
	assert(particles[id] != nullptr);
	int i = 0;
	bool encontrado = false;
	while (i < specificForceGenerators[id].size() && !encontrado) {
		encontrado = specificForceGenerators[id][i] == fg;
		i++;
	}
	if (encontrado) i--;

	if(canBeAddedTwice || !encontrado)
	{
		specificForceGenerators[id].push_back(fg);
		return fg;
	}
	else {
			return specificForceGenerators[id][i];

	}
}

bool ParticleSystem::removeForceGeneratorFromParticleId(std::shared_ptr<ForceGenerator> fg, const int id)
{
	assert(id >= 0 && id < STATIC_MAX_PARTICLE_COUNT);
	assert(particles[id]!= nullptr);

	auto it = specificForceGenerators[id].begin();;
	bool encontrado = false;
	while (it!=specificForceGenerators[id].end() && !encontrado) {
		encontrado = *it == fg;
		it++;
	}
	if (encontrado) {
		it--;
		specificForceGenerators[id].erase(it);
	}
	return encontrado;
}

bool ParticleSystem::removeForceGenerator(std::shared_ptr<ForceGenerator> fg)
{
	bool encontrado = false;
	int i = 0;
	while (i < STATIC_MAX_FORCEGEN_COUNT || !encontrado) {
		encontrado = generalForceGenerators[i] == fg;
		
		i++;
	}
	if (encontrado) {
		i--;
		generalForceGenerators[i].reset();
		generalForceGenerators[i] = nullptr;
	}
	return encontrado;
}

void ParticleSystem::updateParticles(float dt,float sceneT)
{
	if (!active) return;
	if (forceGeneratorsActive) {
		for (int fi = 0;fi < STATIC_MAX_FORCEGEN_COUNT;fi++) {
			std::shared_ptr<ForceGenerator> fgen = generalForceGenerators[fi];
			if (fgen != nullptr && fgen->getActive()) {
				fgen->update(sceneT);
			}
		}
	}

	for (int i = 0; i < STATIC_MAX_PARTICLE_COUNT;i++) {
		if (particles[i] != nullptr)
			if (particles[i]->GetAlive())
			{
				Vector3D forceSum = Vector3D::Zero;
				if(particles[i]->w!=0)
				{
					if (forceGeneratorsActive) {
						for (int fi = 0;fi < STATIC_MAX_FORCEGEN_COUNT;fi++) {
							std::shared_ptr<ForceGenerator> fgen = generalForceGenerators[fi];
							if (fgen != nullptr && fgen->getActive()) {
								forceSum += fgen->CalculateForce(particles[i]);//a = F/m = F*w
							}
						}
					}
					particles[i]->a = forceSum * particles[i]->w;
				}

				particles[i]->Integrate(dt);

				if (!particles[i]->GetAlive())
				{
					emptySpaces.push(i);
					delete particles[i];
					particles[i] = nullptr;
				}
			}
	}
}
