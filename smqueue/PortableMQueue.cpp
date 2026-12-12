/*
* This software is distributed under multiple licenses;
* see the COPYING file in the main directory for licensing
* information for this specific distribution.
*/

#include "PortableMQueue.h"
#include <cerrno>
#include <chrono>
#include <cstring>

static std::chrono::system_clock::time_point timespecToTimePoint(const struct timespec &ts)
{
	return std::chrono::time_point_cast<std::chrono::system_clock::duration>(
		std::chrono::system_clock::from_time_t(ts.tv_sec) +
		std::chrono::nanoseconds(ts.tv_nsec));
}

int PortableMQueue::send(const char *data, size_t len)
{
	std::unique_lock<std::mutex> lock(mMutex);
	mCond.wait(lock, [this]{ return mQueue.size() < mMaxMessages; });
	mQueue.emplace_back(data, len);
	lock.unlock();
	mCond.notify_all();
	return 0;
}

ssize_t PortableMQueue::timedreceive(char *buf, size_t bufsize, const struct timespec &absTimeout)
{
	std::unique_lock<std::mutex> lock(mMutex);
	if (!mCond.wait_until(lock, timespecToTimePoint(absTimeout), [this]{ return !mQueue.empty(); })) {
		errno = ETIMEDOUT;
		return -1;
	}
	std::string msg = std::move(mQueue.front());
	mQueue.pop_front();
	lock.unlock();
	mCond.notify_all();	// wake any sender blocked on a full queue
	if (msg.size() > bufsize) {
		errno = EMSGSIZE;
		return -1;
	}
	memcpy(buf, msg.data(), msg.size());
	return (ssize_t)msg.size();
}

size_t PortableMQueue::size()
{
	std::lock_guard<std::mutex> lock(mMutex);
	return mQueue.size();
}
