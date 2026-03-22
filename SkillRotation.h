#pragma once

#include <vector>

enum class SkillId
{
	SkillNone,
	Skill1,
	Skill2,
	Skill3
};

class SkillRotation
{
	std::vector<SkillId> rotation;

	static std::vector<SkillId> getNewRotation();

	void populateRotationIfNeeded();
	void updateTopAndBottomSkills();

public:
	SkillId bottomSkill{}, topSkill{};

	SkillRotation();

	void removeBottomSkill();
	void removeTopSkill();
};

