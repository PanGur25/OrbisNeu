// An open file of a mod

namespace GOTHIC_ENGINE {

	class ModStream
	{
	public:
		explicit ModStream(const ModPlace& place);
		~ModStream();

		bool IsOpen() const { return file != INVALID_HANDLE_VALUE; }

		// The answers are the ones of the library of the archives
		long Read(char* buffer, long wanted);
		long Seek(long newPosition);
		long Tell() const { return position; }
		long Size() const { return size; }

	private:
		static const DWORD BLOCK = 64 * 1024; // the engine reads a world by a few bytes, the disk gives a whole block

		const HANDLE file; // of its own, so that a stream does not move the position of another one
		const DWORD begin, size;
		DWORD position;

		std::vector<char> block;
		DWORD blockBegin, blockLength; // which part of the file is in the block

		DWORD ReadDisk(char* buffer, DWORD wanted) const;

		ModStream(const ModStream&);
		ModStream& operator=(const ModStream&);
	};
}
