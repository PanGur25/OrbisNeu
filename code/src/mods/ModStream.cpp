// An open file of a mod

namespace GOTHIC_ENGINE {

	ModStream::ModStream(const ModPlace& place) :
		file(CreateFileA(place.archive.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL)),
		begin(place.file.offset), size(place.IsLocal() ? GetFileSize(file, NULL) : place.file.size), position(0), blockBegin(0), blockLength(0)
	{
	}

	ModStream::~ModStream()
	{
		if (IsOpen()) CloseHandle(file);
	}

	DWORD ModStream::ReadDisk(char* buffer, DWORD wanted) const
	{
		DWORD done = 0;

		SetFilePointer(file, begin + position, NULL, FILE_BEGIN);
		ReadFile(file, buffer, wanted, &done, NULL);
		return done;
	}

	long ModStream::Read(char* buffer, long wanted)
	{
		if (wanted <= 0 || position >= size) return 0;

		const DWORD all = min((DWORD)wanted, size - position);
		DWORD done = 0;

		while (done < all)
		{
			const DWORD left = all - done;
			DWORD part;

			if (position >= blockBegin && position - blockBegin < blockLength)
			{
				part = min(left, blockBegin + blockLength - position);
				memcpy(buffer + done, &block[position - blockBegin], part);
			}
			else if (left >= BLOCK)
			{
				part = ReadDisk(buffer + done, left);
				if (!part) break;
			}
			else
			{
				block.resize(BLOCK);
				blockBegin = position;
				blockLength = ReadDisk(&block[0], min(BLOCK, size - position));
				if (!blockLength) break;
				continue;
			}

			position += part;
			done += part;
		}

		return done;
	}

	long ModStream::Seek(long newPosition)
	{
		if (newPosition < 0) return -1;

		position = newPosition;
		return position < size ? newPosition : -1;
	}
}
