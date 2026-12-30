// See EffectPick.h

namespace GOTHIC_ENGINE {

	EffectPick::EffectPick(const zVEC3& origin, const zVEC3& ray) : origin(origin), direction(ray), nearest(NULL), nearestDistance(0.0f)
	{
		direction.Normalize();
	}

	bool EffectPick::IsEffect(zCVob* vob)
	{
		zCVisual* const visual = vob->GetVisual();
		return visual && visual->CastTo<zCParticleFX>();
	}

	bool EffectPick::IsNear(const zVEC3& point, float size, float& distance) const
	{
		const float PIXELS = 10.0f; // a far or a small one must not need an exact click

		const zVEC3 way = point - origin;
		const float along = way.Dot(direction);

		if (along <= 0.0f) return false;

		const float reach = max(size, along * PIXELS / ogame->GetCamera()->viewDistanceX);

		if ((way - direction * along).Length_Sqr() > reach * reach) return false;

		distance = along;
		return true;
	}

	bool EffectPick::Meets(zCVob* vob, float& distance) const
	{
		const float MIDDLE = 15.0f;
		const float VISIBLE_PART = 0.35f; // of the side of a particle: its picture is transparent at the edges
		const float BIGGEST = 75.0f;      // fog is everywhere, it must not cover the scene again
		const float FAINT = 10.0f;        // of 255

		bool met = IsNear(vob->GetPositionWorld(), MIDDLE, distance);

		for (zTParticle* particle = vob->GetVisual()->CastTo<zCParticleFX>()->firstPart; particle; particle = particle->next)
		{
			float now;

			if (particle->alpha < FAINT) continue;
			if (!IsNear(particle->position, min(max(particle->size[0], particle->size[1]) * VISIBLE_PART, BIGGEST), now)) continue;

			if (!met || now < distance) distance = now;
			met = true;
		}

		return met;
	}

	bool EffectPick::Take(zCVob* vob)
	{
		float distance;

		if (!IsEffect(vob)) return false;

		if (Meets(vob, distance) && (!nearest || distance < nearestDistance))
		{
			nearest = vob;
			nearestDistance = distance;
		}

		return true;
	}

	zCVob* EffectPick::GetInFront(const zTTraceRayReport& found) const
	{
		const float TOUCHING = 10.0f; // a flame on a torch: the middle of a particle can lie inside of the model
		const float IN_WALL = 50.0f;  // a wall cannot be chosen, and effects often stand in it with their middle

		if (!nearest || !found.foundHit) return nearest;

		return (found.foundIntersection - origin).Length() + (found.foundVob ? TOUCHING : IN_WALL) < nearestDistance ? NULL : nearest;
	}
}
