#pragma once

#include "paper2_scotland2/shared/logger.hpp"
#include "static-defines.hpp"

#include <fmt/core.h>
#include <fstream>
#include <mutex>
#include <string>
#include <string_view>

constexpr auto PaperLogger = Paper::ConstLoggerContext(MOD_ID);

namespace CustomPillows::TraceLog {
    /// @brief writes a line to trace.log right away (no buffering), so the last line is what happened right before a crash
    /// the file is recreated on every game launch
    inline void Write(const std::string& line) {
        static std::mutex mutex;
        static bool started = false;
        std::lock_guard<std::mutex> lock(mutex);

        std::ofstream out(PATH "trace.log", started ? std::ios::out | std::ios::app : std::ios::out | std::ios::trunc);
        if (!out) return;
        started = true;
        out << line << std::endl;
    }
}

// include this header AFTER the game headers in a source file, these macro names are common enough to collide with identifiers in them
#define INFO(...) do { PaperLogger.info(__VA_ARGS__); ::CustomPillows::TraceLog::Write(fmt::format(__VA_ARGS__)); } while (0)
#define ERROR(...) do { PaperLogger.error(__VA_ARGS__); ::CustomPillows::TraceLog::Write("ERROR: " + fmt::format(__VA_ARGS__)); } while (0)
#define CRITICAL(...) do { PaperLogger.critical(__VA_ARGS__); ::CustomPillows::TraceLog::Write("CRITICAL: " + fmt::format(__VA_ARGS__)); } while (0)
#define DEBUG(...) do { PaperLogger.debug(__VA_ARGS__); ::CustomPillows::TraceLog::Write(fmt::format(__VA_ARGS__)); } while (0)
