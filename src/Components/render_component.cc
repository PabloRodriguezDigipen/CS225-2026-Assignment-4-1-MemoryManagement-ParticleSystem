#pragma once

#include "AECore/inc/AEEngine.h"
#include "../Framework/entity.hh"

#include "render_component.hh"
#include "position_component.hh"

RenderComponent::RenderComponent() : Component("Render")
{

}

void RenderComponent::Draw()
{
	if (mOwner->active) {
		PositionComponent* position = static_cast<PositionComponent*>(mOwner->getComponent("Position"));
		AEGfxCircle(position->getX(), position->getY(), 3, AEGfxColor(255, 0, 0), 20);
	}
}

RenderComponent::~RenderComponent() {

}