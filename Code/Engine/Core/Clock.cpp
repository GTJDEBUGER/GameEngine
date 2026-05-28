#include "Engine/Core/Clock.hpp"
#include "Engine/Core/Time.hpp"
#include "Engine/Math/MathUtils.hpp"

//---------------------------------------------------------------------------------------------------------------
Clock::Clock()
{
	m_parent = GetSystemClock();
	m_parent->AddChild(this);
}

//---------------------------------------------------------------------------------------------------------------
Clock::Clock(Clock* parent)
{
	m_parent = parent;
	if (m_parent != nullptr) {
		m_parent->AddChild(this);
	}
}

//---------------------------------------------------------------------------------------------------------------
Clock::~Clock()
{
	if (m_parent) {
		m_parent->RemoveChild(this);
	}
	for (Clock* child : m_children) {
		child->m_parent = nullptr;
	}
	m_children.clear();
}

//---------------------------------------------------------------------------------------------------------------
void Clock::Reset()
{
	m_lastUpdateTimeInSeconds = 0.0;
	m_totalSeconds = 0.0;
	m_deltaSeconds = 0.0;
	m_frameCount = 0;
}

//---------------------------------------------------------------------------------------------------------------
bool Clock::IsPaused() const
{
	return m_isPaused;
}

//---------------------------------------------------------------------------------------------------------------
void Clock::Pause()
{
	m_isPaused = true;
}

//---------------------------------------------------------------------------------------------------------------
void Clock::Unpause()
{
	m_isPaused = false;
}

//---------------------------------------------------------------------------------------------------------------
void Clock::TogglePause()
{
	m_isPaused = !m_isPaused;
}

//---------------------------------------------------------------------------------------------------------------
void Clock::StepSingleFrame()
{
	m_stepSingleFrame = true;
}

//---------------------------------------------------------------------------------------------------------------
void Clock::SetTimeScale(double timeScale)
{
	m_timeScale = timeScale;
}

//---------------------------------------------------------------------------------------------------------------
double Clock::GetTimeScale() const
{
	return m_timeScale;
}

//---------------------------------------------------------------------------------------------------------------
double Clock::GetDeltaSeconds() const
{
	return m_deltaSeconds;
}

//---------------------------------------------------------------------------------------------------------------
double Clock::GetTotalSeconds() const
{
	return m_totalSeconds;
}

//---------------------------------------------------------------------------------------------------------------
double Clock::GetFrameRate() const
{
	if (m_deltaSeconds > 0.0) {
		return 1.0 / m_deltaSeconds;
	}
	return -1.0f;
}

//---------------------------------------------------------------------------------------------------------------
int Clock::GetFrameCount() const
{
	return m_frameCount;
}

//---------------------------------------------------------------------------------------------------------------
Clock* Clock::GetSystemClock()
{
	static Clock systemClock(nullptr);
	return &systemClock;
}

//---------------------------------------------------------------------------------------------------------------
void Clock::TickSystemClock()
{
	GetSystemClock()->Tick();
}

//---------------------------------------------------------------------------------------------------------------
void Clock::Tick()
{
	double currentTimeInSeconds = GetCurrentTimeSeconds();
	double deltaTimeInSeconds = currentTimeInSeconds - m_lastUpdateTimeInSeconds;
	deltaTimeInSeconds = GetClamped(deltaTimeInSeconds, 0.0, m_maxDeltaSeconds);
	m_lastUpdateTimeInSeconds = currentTimeInSeconds;

	Advance(deltaTimeInSeconds);
}

//---------------------------------------------------------------------------------------------------------------
void Clock::Advance(double deltaTimeSeconds)
{
	if(IsPaused() && !m_stepSingleFrame) {
		m_deltaSeconds = 0.0;
		return;
	}
	if (m_stepSingleFrame) {
		m_stepSingleFrame = false;
		Pause();
	}
	m_deltaSeconds = deltaTimeSeconds * m_timeScale;
	m_totalSeconds += m_deltaSeconds;
	m_frameCount++;
	for (int i = 0; i < (int)m_children.size(); i++) {
		m_children[i]->Advance(m_deltaSeconds);
	}
}

//---------------------------------------------------------------------------------------------------------------
void Clock::AddChild(Clock* childClock)
{
	m_children.push_back(childClock);
}

//---------------------------------------------------------------------------------------------------------------
void Clock::RemoveChild(Clock* childClock)
{
	for (int i = 0; i < (int)m_children.size(); i++) {
		if (m_children[i] == childClock) {
			m_children.erase(m_children.begin() + i);
			return;
		}
	}
}
