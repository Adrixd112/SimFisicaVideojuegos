#include "SpringForceGenerator.h"
#include "Particle.h"
Vector3D SpringForceGenerator::CalculateForce(Particle* particle)
{
	Vector3D relative_pos_vector = baseParticle->GetPosition() - particle->GetPosition();
	Vector3D force;

	const double length = relative_pos_vector.magnitude();
	const double dx = length - resting_length;

	force = relative_pos_vector.normalize() * dx * k;
	return force;
}
