#pragma once

class Object
{
public:
	virtual double BMJ() = 0; //表面积
	virtual double TJ() = 0; //体积
	virtual ~Object() {};
};