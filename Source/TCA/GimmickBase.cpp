
#include "GimmickBase.h"
#include "GimmickSwitch.h"

void AGimmickBase::BeginPlay()
{
	Super::BeginPlay();

	UpdateActivation(true);
}

void AGimmickBase::RegisterSwitch_Implementation(AGimmickSwitch* Switch)
{
	if (Switch)
	{
		RegisteredSwitches.AddUnique(Switch);
	}
}

void AGimmickBase::OnSwitchChanged_Implementation(AGimmickSwitch* Switch, bool bIsOn)
{
	UpdateActivation(false);
}

bool AGimmickBase::EvaluateCondition() const
{
	if (RegisteredSwitches.Num() == 0)
	{
		return false;
	}

	if (Condition == EGimmickCondition::AllSwitchesOn)
	{
		for (const AGimmickSwitch* Switch : RegisteredSwitches)
		{
			if (Switch == nullptr || !Switch->IsOn())
			{
				return false;
			}
		}
		return true;
	}

	for (const AGimmickSwitch* Switch : RegisteredSwitches)
	{
		if (Switch && Switch->IsOn())
		{
			return true;
		}
	}
	return false;
}

void AGimmickBase::UpdateActivation(bool bInstant)
{
	const bool bNewActive = EvaluateCondition();

	if (bNewActive != bIsActive || bInstant)
	{
		bIsActive = bNewActive;
		OnActivationChanged(bIsActive, bInstant);
	}
}