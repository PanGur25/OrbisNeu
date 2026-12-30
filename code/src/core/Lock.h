// Holds a critical section until the end of the block

namespace GOTHIC_ENGINE {

	class LockGuard
	{
	public:
		explicit LockGuard(CRITICAL_SECTION& section) : section(section) { EnterCriticalSection(&section); }
		~LockGuard() { LeaveCriticalSection(&section); }

	private:
		CRITICAL_SECTION& section;

		LockGuard(const LockGuard&);
		LockGuard& operator=(const LockGuard&);
	};
}
