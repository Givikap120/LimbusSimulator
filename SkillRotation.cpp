#include "SkillRotation.h"

#include "RandomUtils.h"

std::vector<SkillId> SkillRotation::getNewRotation()
{
	std::vector<SkillId> rotation = { SkillId::Skill1, SkillId::Skill1, SkillId::Skill1,
				 SkillId::Skill2, SkillId::Skill2, SkillId::Skill3 };

	RandomUtils::shuffleVector(rotation);

	return rotation;
}

void SkillRotation::populateRotationIfNeeded()
{
	if (rotation.size() > 6) return;

	auto newRotation = getNewRotation();
	rotation.insert(rotation.begin(), newRotation.begin(), newRotation.end());
}

void SkillRotation::updateTopAndBottomSkills()
{
	bottomSkill = rotation[rotation.size() - 1];
	topSkill = rotation[rotation.size() - 2];
}

SkillRotation::SkillRotation()
{
	rotation = getNewRotation();
	populateRotationIfNeeded();
	updateTopAndBottomSkills();
}

void SkillRotation::removeBottomSkill()
{
	rotation.erase(rotation.end() - 1);
	populateRotationIfNeeded();
	updateTopAndBottomSkills();
}

void SkillRotation::removeTopSkill()
{
	rotation.erase(rotation.end() - 2);
	populateRotationIfNeeded();
	updateTopAndBottomSkills();
}
