#include <AEEngine.h>
#include <imgui/imgui.h>
#include "Level 1.h"
#include "../Components/particle_entity.hh"
#include "../Components/render_component.hh"
#include "../Components/position_component.hh"
#include <algorithm>
#include <functional>

//rng for the particles' directions after being shot
#include <random>
std::random_device rd;
std::mt19937 gen(rd());
std::uniform_real_distribution<float> dist(-30.0f, 30.0f);

int frame = 0;

int mode = 0;

//vector of particles to acces them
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

	//get the mouse's postion
	AEVec2 mousePos = AEGetMouseData().position;

	//create 10 particles
	Particle* particle = nullptr;
	for (int i = 0; i < 10; i++) {

		//generate a random direction for the particle
		float x = dist(gen);
		float y = dist(gen);
		particle = new Particle(x/10.f, y/10.f);

		//attach render an position components to the particle, putting it on the mouse position
		PositionComponent* position = new PositionComponent(mousePos.x, mousePos.y);
		particle->attach(position);
		RenderComponent* render = new RenderComponent();
		particle->attach(render);

		//push the particle to the vector container
		particles.push_back(particle);
	}

	//for all the existing particles
	for (auto i = particles.begin(); i != particles.end(); ) {
		Particle* particle = *i;

		//update and draw them
		particle->Update();
		particle->Draw();

		//if the particle is active, pass to the next one
		if (particle->active)
			i++;
		//if its innactive, delete the particle and erase it from the vector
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

	//loop and delete the stored particles
	for (int i = 0; i < particles.size(); i++)
        delete particles[i];

	//clear the vector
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

