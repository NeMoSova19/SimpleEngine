#include <Engine/Events/Event.hpp>
#include <queue>
#include <Windows.h>

struct CriticalSection {
	CriticalSection() {
		InitializeCriticalSection(&cs);
	}
	~CriticalSection()
	{
		DeleteCriticalSection(&cs);
	}
	CriticalSection(CriticalSection&&) = delete;

	void Lock() {
		EnterCriticalSection(&cs);
	}

	void Unlock() {
		LeaveCriticalSection(&cs);
	}

private:
	CRITICAL_SECTION cs;
};

std::queue<Event> q;

CriticalSection cs;

std::string Event::Type2String(Type const& t)
{
	switch (t)
	{
		case Type::WindowCreate: return "WindowCreate";
		case Type::WindowResize: return "WindowResize";
		case Type::WindowActivate: return "WindowActivate";
		case Type::WindowSetFocus: return "WindowSetFocus";
		case Type::WindowLostFocus: return "WindowLostFocus";
		case Type::MouseMove: return "MouseMove";
		case Type::MouseLeave: return "MouseLeave";
		case Type::MouseEnter: return "MouseEnter";
		case Type::MousePress: return "MousePress";
		case Type::MouseRelease: return "MouseRelease";
		case Type::MouseWheel: return "MouseWheel";
		case Type::KeyboardPress: return "KeyboardPress";
		case Type::KeyboardRelease: return "KeyboardRelease";
		case Type::KeyboardChar: return "KeyboardChar";
	}

	return "";
}

void Event::PushToQueue()
{
	cs.Lock();
	q.push(*this);
	cs.Unlock();
}

bool Event::PullEvents(Event& e)
{
	if (q.empty()) return false;

	e = q.front();
	
	cs.Lock();
	q.pop();
	cs.Unlock();

	return true;
}

void Event::PushToQueue(Event&& e)
{
	cs.Lock();
	q.push(std::move(e));
	cs.Unlock();
}
