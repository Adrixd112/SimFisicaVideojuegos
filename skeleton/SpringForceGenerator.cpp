#include "SpringForceGenerator.h"
#include "Particle.h"
#include "BetterParticle.h"


void SpringForceGenerator::addForces(GenericBetterParticle** particleArray)
{
	Vector3D relative_pos_vector = particleArray[particleIDs[0]]->GetPosition() - particleArray[particleIDs[1]]->GetPosition();
	Vector3D force;

	const double length = relative_pos_vector.magnitude();
	const double dx = length - resting_length;

	force = relative_pos_vector.normalize() * dx * k;
	
	particleArray[particleIDs[1]]->addForce( force);
	particleArray[particleIDs[0]]->addForce(-force);
}
