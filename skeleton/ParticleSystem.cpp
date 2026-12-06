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
		singleUpdateForceGenerators[i] = nullptr;
		emptyGeneralForceGeneratorSpaces.push(STATIC_MAX_FORCEGEN_COUNT - i - 1);
		emptySingleUpdateForceGeneratorSpaces.push(STATIC_MAX_FORCEGEN_COUNT - i - 1);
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
	if(particles[posInParticleArray] != nullptr) delete particles[posInParticleArray];
	particles[posInParticleArray] = new BetterParticle<void>(pos, v, deathCountdown, damping);
	return static_cast<BetterParticle<void>*>(particles[posInParticleArray]);
}

int ParticleSystem::addParticleGetPos(const Vector3D& pos, const Vector3D& v, float deathCountdown, double damping, double w)
{
	if (emptySpaces.empty())	return -1;
	int posInParticleArray = emptySpaces.top();emptySpaces.pop();
	if(particles[posInParticleArray] != nullptr) delete particles[posInParticleArray];
	particles[posInParticleArray] = new BetterParticle<void>(pos, v, deathCountdown, damping, w);
	return posInParticleArray;
}

int ParticleSystem::addParticleGetPos(const Vector3D& pos, BetterParticle<void>*& particleAdded, const Vector3D& v, float deathCountdown, double damping, double w)
{
	int posInArray = addParticleGetPos(pos,v,deathCountdown,damping,w);
	if (posInArray != -1)
	{
		particleAdded = static_cast<BetterParticle<void>*>(particles[posInArray]);
	}
	else {
		particleAdded = nullptr;
	}
	return posInArray;
}

int ParticleSystem::addParticleGetPos_PVM(const Vector3D& pos, const Vector3D& v, double m, float deathCountdown, double damping)
{
	int posInArray = addParticleGetPos(pos, v, deathCountdown, damping, 1/m);
	return posInArray;
}



std::shared_ptr<ForceGenerator> ParticleSystem::addForceGenerator(std::shared_ptr<ForceGenerator> fg)
{
	if (emptyGeneralForceGeneratorSpaces.empty())	return nullptr;
	int posInForceGenArray = emptyGeneralForceGeneratorSpaces.top();emptyGeneralForceGeneratorSpaces.pop();
	generalForceGenerators[posInForceGenArray] = fg;

	return fg;
}

std::shared_ptr<SingleUpdateForceGenerator> ParticleSystem::addForceGenerator(std::shared_ptr<SingleUpdateForceGenerator> fg)
{
	if (emptySingleUpdateForceGeneratorSpaces.empty())	return nullptr;
	int posInForceGenArray = emptySingleUpdateForceGeneratorSpaces.top();emptySingleUpdateForceGeneratorSpaces.pop();
	singleUpdateForceGenerators[posInForceGenArray] = fg;

	return fg;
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
		emptyGeneralForceGeneratorSpaces.push(i);
	}
	return encontrado;
}

bool ParticleSystem::removeForceGenerator(std::shared_ptr<SingleUpdateForceGenerator> fg)
{
	bool encontrado = false;
	int i = 0;
	while (i < STATIC_MAX_FORCEGEN_COUNT || !encontrado) {
		encontrado = singleUpdateForceGenerators[i] == fg;
		i++;
	}
	if (encontrado) {
		i--;
		singleUpdateForceGenerators[i].reset();
		singleUpdateForceGenerators[i] = nullptr;
		emptySingleUpdateForceGeneratorSpaces.push(i);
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

		//update y superposici�n de fuerzas de los generadores
		for (int fi = 0;fi < STATIC_MAX_FORCEGEN_COUNT;fi++) {
			std::shared_ptr<SingleUpdateForceGenerator> fgen = singleUpdateForceGenerators[fi];
			if (fgen != nullptr && fgen->getActive()) {
				fgen->update(sceneT);
				if(fgen->canCalculateForces(particles))
				fgen->addForces(particles);
			}
		}

		//furezas generales e integracion
		for (int i = 0; i < STATIC_MAX_PARTICLE_COUNT;i++) {
			if (particles[i] != nullptr)
				if (particles[i]->GetAlive())
				{
					if (particles[i]->getW() != 0)
						for (int fi = 0;fi < STATIC_MAX_FORCEGEN_COUNT;fi++) {
							std::shared_ptr<ForceGenerator> fgen = generalForceGenerators[fi];
							if (fgen != nullptr && fgen->getActive()) {
								particles[i]->addForce(fgen->CalculateForce(particles[i]));
							}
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
	

}
