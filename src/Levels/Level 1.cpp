#include <AEEngine.h>
#include <imgui/imgui.h>
#include "Level 1.h"
#include "../Components/particle_entity.hh"
#include "../Components/render_component.hh"
#include "../Components/position_component.hh"
#include <random>
#include <algorithm>
#include <functional>

std::random_device rd;
std::mt19937 gen(rd());
std::uniform_real_distribution<float> dist(-3.0f, 3.0f);

int frame = 0;

int mode = 0;

std::vector<Particle*> particles;

bool ShowFrameworkMenu();

void Level_1_Load()
{

}

void Level_1_Init()
{

}

void Level_1_Update()
{
	printf("frame %i \n", frame);
	frame++;

	// core keyboard shortcuts and GUI, do not delete this code!
	KeyboardInput();
	bool guiActive = ShowFrameworkMenu();

	AEVec2 mousePos = AEGetMouseData().position;

	Particle* particle = nullptr;
	for (int i = 0; i < 10; i++) {
		float x = dist(gen);
		float y = dist(gen);
		particle = new Particle(x, y);

		PositionComponent* position = new PositionComponent(mousePos.x, mousePos.y);
		particle->attach(position);
		RenderComponent* render = new RenderComponent();
		particle->attach(render);

		particles.push_back(particle);
	}

	for (auto i = particles.begin(); i != particles.end(); ) {
		Particle* particle = *i;

		particle->Update();
		particle->Draw();

		if (particle->active) {
			i++;
		}
		else {
			delete particle;
			i = particles.erase(i);
		}
	}
}

void Level_1_Render()
{
	// clear frame buffer, do not delete this code
	AEGfxSetClearColor(AEGfxColor(0, 0, 0));
	AEGfxClearBuffer();

}

void Level_1_Free()
{
	// Clean up particle system
	for (int i = 0; i < particles.size(); i++)
        delete particles[i];

    particles.clear();
}

void Level_1_Unload()
{

}

void KeyboardInput()
{
	if (AEInputKeyTriggered('R'))
		AESetGameStateNext(AE_GS_RESTART);
	if (AEInputKeyTriggered('Q') && AEInputKeyPressed(AE_KEY_CTRL))
		AESetGameStateNext(AE_GS_QUIT);
}

bool ShowFrameworkMenu()
{
	bool isGuiActive = false;
	mode = 0;

	// show File options 
	if (ImGui::BeginMainMenuBar())
	{
		if (ImGui::BeginMenu("Mode")) {

			if (ImGui::MenuItem("Restart", "1"))
				mode = 1;

			ImGui::EndMenu();
		}

		auto mSize = ImGui::GetWindowHeight();
		AEVec2 mouseVP = AEGetMouseData().position + AEVec2((float)AEGetSysWindowWidth() / 2.0f, (float)AEGetSysWindowHeight() / 2.0f);
		auto inMenu = mouseVP.y >= (AEGetSysWindowHeight() - mSize);
		isGuiActive = ImGui::IsAnyItemActive() || ImGui::IsAnyItemHovered() || inMenu;

		ImGui::EndMainMenuBar();
	}

	if (mode == 1) {
		AESetGameStateNext(AE_GS_RESTART);
	}

	return isGuiActive;
}

