#pragma once
class menu
{
public:
	static menu* get();
	void init();
	void main();
private:
	void lable();
	void pre_base();
	void base();
	void cursor();
};
