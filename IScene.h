#pragma once

class IScene {
public:
	virtual ~IScene() {};
public:
	virtual void HandleInput() = 0;
	virtual void Update(float DeltaTime) = 0; 
	virtual void Render() = 0; 
	virtual void Initialize() {};
};