/*
 * Copyright (c) 2022 Salesforce, Inc.
 * All rights reserved.
 * SPDX-License-Identifier: BSD-3-Clause
 * For full license text, see the LICENSE.txt file in the repo root or https://opensource.org/licenses/BSD-3-Clause
 */
#pragma once

#include <cstdint>
#include <string>

class Time
{
public:
	static int GetTimezoneMinutes(const std::string& timezoneStr);

	// Parses a strict "YYYY-MM-DD" Gregorian calendar date and stores the Unix
	// timestamp of midnight UTC on that date. Returns false for malformed or
	// non-existent dates.
	static bool ParseUTCDate(const std::string& dateStr, int64_t& outTimestamp);

	// Formats the UTC calendar date of a Unix timestamp as "YYYY/MM/DD", the
	// format accepted by Perforce date revision specifiers.
	static std::string FormatPerforceDate(int64_t timestamp);
};
