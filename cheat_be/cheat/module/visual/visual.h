#pragma once

class visual
{
public:
	static visual* get();
	void init();
	void main();

private:
	void fov();
	void flash_light();
};

