/**
 * fenv-schema worker — minimal file logger
 *
 * The worker runs on a single dump thread; logging therefore needs no lock. Log
 * lines go to `%TEMP%\fenv-schema-worker.log` and to the debugger. The
 * self-test calls SetLogEnabled(false) so its output stays deterministic.
 */
#pragma once
#ifndef FENV_WORKER_LOG_HPP
#define FENV_WORKER_LOG_HPP

namespace fenv::worker {

void SetLogEnabled(bool enabled);
bool LogEnabled();

void LogInit(const char *name);
void LogShutdown();
void LogLine(const char *format, ...);

} // namespace fenv::worker

#endif // FENV_WORKER_LOG_HPP
