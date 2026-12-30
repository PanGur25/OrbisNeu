// See EffectBox.h

namespace GOTHIC_ENGINE {

	EffectBoxes effectBoxes;

	zCVob* EffectBoxes::FindEffect(const zTBBox3D* drawn)
	{
		zCVob* vob = theApp.pickedVob && drawn == &theApp.pickedVob->bbox3D ? theApp.pickedVob : NULL;

		for (uint i = 0; !vob && i < theApp.SelectedVobs.GetNum(); i++)
		{
			if (theApp.SelectedVobs[i] && drawn == &theApp.SelectedVobs[i]->bbox3D) vob = theApp.SelectedVobs[i];
		}

		return vob && EffectPick::IsEffect(vob) ? vob : NULL;
	}

	// The visible particles, from the middle of the effect. False: there are none now
	bool EffectBoxes::Measure(zCVob* vob, zVEC3& mins, zVEC3& maxs)
	{
		const float VISIBLE_PART = 0.35f; // of the side of a particle: its picture is transparent at the edges
		const zVEC3 middle = vob->GetPositionWorld();
		bool found = false;

		for (zTParticle* particle = vob->GetVisual()->CastTo<zCParticleFX>()->firstPart; particle; particle = particle->next)
		{
#if ENGINE >= Engine_G2
			const zVEC3 place = particle->positionWS - middle;
#else
			const zVEC3 place = particle->position - middle;
#endif
			const float size = max(fabsf(particle->size[0]), fabsf(particle->size[1])) * VISIBLE_PART;

			for (int i = 0; i < 3; i++)
			{
				if (!found || place[i] - size < mins[i]) mins[i] = place[i] - size;
				if (!found || place[i] + size > maxs[i]) maxs[i] = place[i] + size;
			}

			found = true;
		}

		return found;
	}

	float EffectBoxes::GetLongestLife(zCParticleFX* effect)
	{
		const float LONGEST = 4000.0f; // some particles live almost for ever

		float life = 0.0f;

		for (zTParticle* particle = effect->firstPart; particle; particle = particle->next) life = max(life, particle->lifeSpan);

		return min(life, LONGEST);
	}

	bool EffectBoxes::TurnsWithVob(zCParticleFX* effect)
	{
		return effect->emitter && (effect->emitter->shpFOR != zPFX_FOR_WORLD || effect->emitter->dirFOR != zPFX_FOR_WORLD);
	}

	bool EffectBoxes::IsSame(const zMAT4& a, const zMAT4& b)
	{
		for (int i = 0; i < 3; i++)
			for (int k = 0; k < 4; k++)
				if (fabsf(a[i][k] - b[i][k]) > (k == 3 ? 0.01f : 0.0001f)) return false;

		return true;
	}

	// The box around the turned box. The columns of a matrix are the axes of the vob
	void EffectBoxes::Turn(const zMAT4& from, const zMAT4& to, zVEC3& mins, zVEC3& maxs)
	{
		const zVEC3 middle = (mins + maxs) * 0.5f;
		const zVEC3 half = (maxs - mins) * 0.5f;

		for (int i = 0; i < 3; i++)
		{
			float place = 0.0f, size = 0.0f;

			for (int k = 0; k < 3; k++)
			{
				const float part = to[i][0] * from[k][0] + to[i][1] * from[k][1] + to[i][2] * from[k][2];

				place += part * middle[k];
				size += fabsf(part) * half[k];
			}

			mins[i] = place - size;
			maxs[i] = place + size;
		}
	}

	void EffectBoxes::ForgetUnseen(float now)
	{
		const float UNSEEN = 1000.0f;

		for (auto it = shapes.begin(); it != shapes.end();)
		{
			if (now - it->second.seen > UNSEEN || now < it->second.seen) it = shapes.erase(it);
			else ++it;
		}
	}

	bool EffectBoxes::Get(const zTBBox3D* drawn, zTBBox3D& smooth)
	{
		const float GROWS = 400.0f;   // ms, most of the way is done in this time
		const float SHRINKS = 700.0f; // slower: particles come and go all the time
		const float EMPTY = 50.0f;    // half of the side without particles

		zCVob* const vob = FindEffect(drawn);

		if (!vob) return false;

		zCParticleFX* const effect = vob->GetVisual()->CastTo<zCParticleFX>();
		const zMAT4& place = vob->trafoObjToWorld;
		const float now = ztimer->totalTimeFloat;

		ForgetUnseen(now);

		auto known = shapes.find(vob);
		const bool first = known == shapes.end() || known->second.visual != effect;
		Shape& shape = shapes[vob];
		zVEC3 mins(-EMPTY, -EMPTY, -EMPTY), maxs(EMPTY, EMPTY, EMPTY);

		if (first)
		{
			Measure(vob, mins, maxs);
			shape.visual = effect;
			shape.base = place;
			shape.mins = mins;
			shape.maxs = maxs;
			shape.settled = now;
		}
		else if (!IsSame(shape.place, place))
		{
			shape.settled = now + GetLongestLife(effect);
		}
		else if (now >= shape.settled)
		{
			if (TurnsWithVob(effect)) Turn(shape.base, place, shape.mins, shape.maxs);
			shape.base = place;

			if (Measure(vob, mins, maxs))
			{
				const float time = now - shape.seen;
				const float grow = 1.0f - expf(-time / GROWS), shrink = 1.0f - expf(-time / SHRINKS);

				for (int i = 0; i < 3; i++)
				{
					shape.mins[i] += (mins[i] - shape.mins[i]) * (mins[i] < shape.mins[i] ? grow : shrink);
					shape.maxs[i] += (maxs[i] - shape.maxs[i]) * (maxs[i] > shape.maxs[i] ? grow : shrink);
				}
			}
		}

		shape.place = place;
		shape.seen = now;

		mins = shape.mins;
		maxs = shape.maxs;
		if (TurnsWithVob(effect)) Turn(shape.base, place, mins, maxs);

		smooth.mins = vob->GetPositionWorld() + mins;
		smooth.maxs = vob->GetPositionWorld() + maxs;
		return true;
	}
}
