#pragma once

//-------------------------------------------------------------------------
class Job
{
public:
	virtual ~Job() = default;
	virtual void Execute() = 0;
};