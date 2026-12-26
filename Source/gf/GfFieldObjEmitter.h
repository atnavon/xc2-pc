#pragma once

#include "gf.h"

#include "mm/Function.h"

MM_NAMESPACE(gf)

struct GfFieldObjEmitterParams
{
	mm::Vec3 Position = mm::Vec3::Zero;
	float Rotation = 0.0f;
	float Angle = MM_PI;
	float Distance = 0.0f;
	float BeginDropTime = 0.0f;
	float InitWaitTime = 0.0f;
	float InitWaitTimeRand = 0.0f;
	bool bBattleChallenge = false;
	const bdat::Sheet* ItemSetSheet = nullptr;
	uint32 ItemSetId = 0;
};

class GfFieldObjEmitter
{
public:
	GfFieldObjEmitter();
	~GfFieldObjEmitter();
	void Create(const GfFieldObjEmitterParams& InParams);
	void Dispose();
	void Update(float InDeltaTime);
	void SeqWaitBeginDrop(float InDeltaTime);
	void SeqWaitEndDrop(float InDeltaTime);
	void CreateItemInfos(GfDropItemEmitParams& InOutEmitParams);
	void CreateItemInfosBattleChallenge(GfDropItemEmitParams& InOutEmitParams);
	bool IsValid() const;
	bool IsEnd() const;

private:
	GfFieldObjEmitterParams Params;
	float Elapsed = 0.0f;
	float EndDropTime = 0.0f;
	bool bEnd = false;
	mm::MemberFunction<void(GfFieldObjEmitter::*)(float)> UpdateFunc;
};

MM_NAMESPACE_END()
