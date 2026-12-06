#include <Geode/Geode.hpp>
#include <Geode/modify/ProfilePage.hpp>
#include <Geode/modify/GJScoreCell.hpp>
#include <Geode/modify/GJCompactUserCell.hpp>
#include <string>

using namespace geode::prelude;

struct Tier {
	int minDemons;
	int maxDemons; // -1 = no upper limit
	const char* name;
	ccColor3B color;
};

// Highest tier first, so the first match wins.
static const Tier TIERS[] = {
	{1000, -1,  "SGM", {255, 215,   0}},
	{ 500, 999, "GM",  {168,  40,  40}},
	{ 201, 499, "IM",  {200,  80,  30}},
	{ 101, 200, "PM",  {150,  60, 200}},
	{  20, 100, "CM",  { 60, 110, 210}},
	{  18,  19, "EL",  {  0, 160, 160}},
	{  16,  17, "L",   { 40, 160,  90}},
	{  11,  15, "P",   {110, 170,  40}},
	{   5,  10, "N",   {150, 150, 150}},
	{   3,   4, "MS",  {120, 120, 120}},
	{   1,   2, "S",   { 90,  90,  90}},
};

static const Tier* tierFor(int demons) {
	for (auto const& t : TIERS) {
		if (demons >= t.minDemons) return &t;
	}
	return nullptr; // 0 demons: no title
}

// Finds the label that shows the player's name, wherever it sits in the layout.
static CCLabelBMFont* findNameLabel(CCNode* root, std::string const& name) {
	if (!root) return nullptr;
	if (auto lbl = typeinfo_cast<CCLabelBMFont*>(root)) {
		if (name == lbl->getString()) return lbl;
	}
	auto children = root->getChildren();
	if (!children) return nullptr;
	for (auto child : CCArrayExt<CCNode*>(children)) {
		if (auto found = findNameLabel(child, name)) return found;
	}
	return nullptr;
}

static CCNode* makeBadge(Tier const& tier, float targetHeight) {
	auto text = CCLabelBMFont::create(tier.name, "bigFont.fnt");
	auto textSize = text->getContentSize();

	auto bg = CCScale9Sprite::create("square02_001.png", {0, 0, 80, 80});
	bg->setContentSize({textSize.width + 28.f, textSize.height + 18.f});
	bg->setColor(tier.color);
	bg->setOpacity(220);

	auto bgSize = bg->getContentSize();
	text->setPosition({bgSize.width / 2.f, bgSize.height / 2.f});
	bg->addChild(text);

	bg->setAnchorPoint({0.f, 0.5f});
	bg->setScale(targetHeight / bgSize.height);
	bg->setID("demon-title-badge"_spr);
	return bg;
}

static void attachTitle(CCNode* root, std::string const& username, int demons,
                        bool centered = false) {
	auto tier = tierFor(demons);
	if (!tier) return;

	auto nameLabel = findNameLabel(root, username);
	if (!nameLabel) return;

	auto parent = nameLabel->getParent();
	if (!parent) return;

	// Remove an old badge if the page reloaded.
	if (auto old = parent->getChildByID("demon-title-badge"_spr)) {
		old->removeFromParent();
	}

	auto scaled = nameLabel->getScaledContentSize();
	auto badge = makeBadge(*tier, scaled.height * 1.05f);

	float nameRight = nameLabel->getPositionX()
		+ scaled.width * (1.f - nameLabel->getAnchorPoint().x);

	if (centered) {
		// Halfway between the end of the name and the start of the play button.
		// buttonLeft is roughly 86% across the row; nudge it if needed.
		float buttonLeft = parent->getContentSize().width * 0.86f;
		float offsetX = 0.f; // positive = right, negative = left
		badge->setAnchorPoint({0.5f, 0.5f});
		badge->setPosition({(nameRight + buttonLeft) / 2.f + offsetX,
		                    nameLabel->getPositionY()});
	} else {
		badge->setPosition({nameRight + 8.f, nameLabel->getPositionY()});
	}

	badge->setZOrder(nameLabel->getZOrder());
	parent->addChild(badge);
}

class $modify(TitleProfilePage, ProfilePage) {
	void loadPageFromUserInfo(GJUserScore* score) {
		ProfilePage::loadPageFromUserInfo(score);
		if (!score) return;
		attachTitle(m_mainLayer, score->m_userName, score->m_demons, true);
	}
};

// Leaderboards
class $modify(TitleScoreCell, GJScoreCell) {
	void loadFromScore(GJUserScore* score) {
		GJScoreCell::loadFromScore(score);
		if (!score) return;
		if (!Mod::get()->getSettingValue<bool>("show-in-lists")) return;
		attachTitle(this, score->m_userName, score->m_demons);
	}
};

// Friends / search lists
class $modify(TitleCompactUserCell, GJCompactUserCell) {
	void loadFromScore(GJUserScore* score) {
		GJCompactUserCell::loadFromScore(score);
		if (!score) return;
		if (!Mod::get()->getSettingValue<bool>("show-in-lists")) return;
		attachTitle(this, score->m_userName, score->m_demons);
	}
};
