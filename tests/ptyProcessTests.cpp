#include "ptyProcess.hpp"

#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>

namespace {

bool WaitForExit(const std::atomic<int> &exitCode) {
	for (int i = 0; i < 300 && exitCode.load() == -999; ++i)
		std::this_thread::sleep_for(std::chrono::milliseconds(10));
	return exitCode.load() != -999;
}

bool TestExitStatus() {
	PtyProcess process;
	PtyProcess::Options options;
	options.program = "/bin/sh";
	options.args = {"-c", "exit 23"};
	options.cwd = "/";
	std::atomic<int> exitCode{-999};

	if (!process.Start(options, {},
					   [&](int code) { exitCode.store(code); }) ||
		!WaitForExit(exitCode) || exitCode.load() != 23) {
		std::cerr << "Expected PTY child exit status 23\n";
		return false;
	}
	process.Stop();
	return true;
}

bool TestInvalidWorkingDirectory() {
	PtyProcess process;
	PtyProcess::Options options;
	options.program = "/bin/sh";
	options.args = {"-c", "exit 0"};
	options.cwd = "/path/that/does/not/exist";
	std::atomic<int> exitCode{-999};

	if (!process.Start(options, {},
					   [&](int code) { exitCode.store(code); }) ||
		!WaitForExit(exitCode) || exitCode.load() != 126) {
		std::cerr << "Expected PTY child to exit with status 126 for invalid cwd\n";
		return false;
	}
	process.Stop();
	return true;
}

bool TestStopReapsChild() {
	PtyProcess process;
	PtyProcess::Options options;
	options.program = "/bin/sleep";
	options.args = {"10"};
	options.cwd = "/";

	if (!process.Start(options, {}, {})) {
		std::cerr << "Failed to start PTY child for stop test\n";
		return false;
	}

	const auto start = std::chrono::steady_clock::now();
	process.Stop();
	if (std::chrono::steady_clock::now() - start >
		std::chrono::seconds(2)) {
		std::cerr << "Stopping PTY child took too long\n";
		return false;
	}
	return true;
}

} // namespace

int main() {
	return TestExitStatus() && TestInvalidWorkingDirectory() &&
				   TestStopReapsChild()
			   ? 0
			   : 1;
}
