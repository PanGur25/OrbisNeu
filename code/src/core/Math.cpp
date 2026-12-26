// Angles, interpolation and other math which is not tied to one topic

namespace GOTHIC_ENGINE {

	double GetAngleBetweenVobs(zCVob* vob, zCVob* target, zVEC3 realUnit)
	{
		zVEC3 targetRel = (target->GetPositionWorld() - vob->GetPositionWorld()).Normalize();

		double angle = acos((realUnit.n[0] * targetRel.n[0] + realUnit.n[2] * targetRel.n[2])
			/ (targetRel.Length() * realUnit.Length())) * 180 / PI;


		return angle;
	}

	float GetAngleBetweenVectors(zVEC3 a, zVEC3 b)
	{

		float angle = 2.0f * atan((a - b).Length() / (a + b).Length());

		angle = angle * 180 / PI;

		return angle;
	}

	int GetRandVal(int min, int max)
	{
		return (rand() % (max - min + 1) + min);
	}

	int GetRandValNegative(int min, int max)
	{
		return min + rand() % (max - min + 1);
	}

	template <class T>
	inline T zLerp(const float t, const T& a, const T& b) {
		return a + t*(b - a);
	}

	template <class T>
	inline void zClamp(T& x, const T min, const T max) {
		if (x<min) x = min; else
			if (x>max) x = max;
	}

	zVEC3 Slerp(zVEC3 start, zVEC3 end, float percent)
	{
		float dot = start.Dot(end);

		zClamp(dot, -1.0f, 1.0f);

		float theta = acos(dot)*percent;
		zVEC3 RelativeVec = end - start*dot;
		RelativeVec.Normalize();

		return ((start*cos(theta)) + (RelativeVec*sin(theta)));
	}

	zVEC3 IsSphIntersect(zVEC3 originPos, zVEC3 sp_pos, zVEC3 radNorm, float radius_sphere)
	{
		zVEC3 diff = originPos - sp_pos;
		float A_Point = radNorm.Dot(radNorm);
		float B_Point = 2 * diff.Dot(radNorm);
		float C_Point = pow(diff.Length(), 2) - pow(radius_sphere, 2);

		float D = B_Point * B_Point - 4 * A_Point * C_Point;

		if (D < 0.0) return NULL;

		zVEC3 t1 = originPos + radNorm*(-B_Point - sqrt(D)) / (2 * A_Point);
		zVEC3 t2 = originPos + radNorm*(-B_Point + sqrt(D)) / (2 * A_Point);

		return t1.Length() <= t2.Length() ? t1 : t2;
	}

	inline float CalcAlphaFromDistToPlane(const zTPlane &camPlane, const zVEC3& pos)
	{
		static float lastZ = -1;
		static float DETAIL_MAX_DIST = -1;
		static float ONE_OVER_DETAIL_MAX_DIST = -1;

		if (zCCamera::activeCam->farClipZ - 1000 != DETAIL_MAX_DIST)
		{
			DETAIL_MAX_DIST = zCCamera::activeCam->farClipZ - 1000;
			if (DETAIL_MAX_DIST<1000) DETAIL_MAX_DIST = 1000;
			ONE_OVER_DETAIL_MAX_DIST = 1.0f / DETAIL_MAX_DIST;
		};

		zREAL dist = camPlane.GetDistanceToPlane(pos);
		if (dist<DETAIL_MAX_DIST)
		{
			dist = dist * 2 - DETAIL_MAX_DIST;
			float alpha = (dist <= 0) ? 1 : zREAL(1.0F) - (dist * ONE_OVER_DETAIL_MAX_DIST);
			return alpha;
		}
		else
		{
			return 0;
		};
	};

	inline float zMin(const float a, const float b) {
		if (a<b) return a;
		else	 return b;
	}

	inline float zMax(const float a, const float b) {
		if (a>b) return a;
		else	 return b;
	}

	inline int zMin(const int a, const int b) {
		if (a<b) return a;
		else	 return b;
	}

	inline int zMax(const int a, const int b) {
		if (a>b) return a;
		else	 return b;
	}

	float zTBBox3D::GetMaxExtent()  { 
		return zREAL(0.5F) * zMax(zMax(maxs[0] - mins[0], maxs[1] - mins[1]), maxs[2] - mins[2]); 
	};

#if ENGINE >= Engine_G2
	zBOOL zVEC3::IsEqualEps(const zVEC3& b) const {								// fuzzy compare with small epsilon
		return ((zAbs(zREAL(n[0] - b.n[0])) < zALG_EQUAL_EPSILON) &&
			(zAbs(zREAL(n[1] - b.n[1])) < zALG_EQUAL_EPSILON) &&
			(zAbs(zREAL(n[2] - b.n[2])) < zALG_EQUAL_EPSILON));
	};
#endif

	std::string zMAT4::ToString()
	{
		std::string result;

		result += "\n";

		for (int i = 0; i < 4; ++i) {
			result += "[";

			for (int j = 0; j < 4; ++j) {
				float value = v[i][j];

				result += std::to_string(value); // Преобразуем число в строку
				if (j < 3) {
					result += ", "; // Добавляем запятую между элементами
				}
			}

			result += "]\n"; // Добавляем символ новой строки
		}

		return result;
	}
}
