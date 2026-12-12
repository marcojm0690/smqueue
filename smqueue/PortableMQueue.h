/*
* This software is distributed under multiple licenses;
* see the COPYING file in the main directory for licensing
* information for this specific distribution.
*/

/*
 * A minimal in-process, thread-safe, bounded blocking message queue, used
 * as a portable drop-in replacement for POSIX message queues (<mqueue.h>)
 * in SmqMessageHandler.
 *
 * <mqueue.h> doesn't exist on macOS at all (Apple never implemented POSIX
 * message queues). The only two queues this codebase ever opens ("/SmqReader"
 * and "/SmqWriter", see SmqReader.cpp/SmqWriter.cpp) are used purely to
 * signal between threads within this same process -- nothing outside this
 * binary ever opens them by name -- so a real named, filesystem-visible IPC
 * primitive was never actually needed; a plain in-process queue is both
 * portable and a better fit for what this is actually used for.
 */

#ifndef PORTABLE_MQUEUE_H_
#define PORTABLE_MQUEUE_H_

#include <string>
#include <deque>
#include <mutex>
#include <condition_variable>
#include <ctime>
#include <sys/types.h>

class PortableMQueue {
public:
	PortableMQueue(size_t maxMessages) : mMaxMessages(maxMessages) {}

	// Blocks while the queue is full. Mirrors mq_send()'s blocking
	// semantics (this codebase never sets O_NONBLOCK). Returns 0 on
	// success.
	int send(const char *data, size_t len);

	// Blocks until a message arrives or absTimeout (a CLOCK_REALTIME
	// deadline, exactly like mq_timedreceive()'s) passes. Returns the
	// message length on success, or -1 with errno set to ETIMEDOUT if the
	// deadline passed first, or EMSGSIZE if bufsize was too small.
	ssize_t timedreceive(char *buf, size_t bufsize, const struct timespec &absTimeout);

	// Best-effort message count, for logging only (mirrors mq_getattr()'s
	// mq_curmsgs).
	size_t size();

private:
	std::mutex mMutex;
	std::condition_variable mCond;
	std::deque<std::string> mQueue;
	size_t mMaxMessages;
};

#endif /* PORTABLE_MQUEUE_H_ */
