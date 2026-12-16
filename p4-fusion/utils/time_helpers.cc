/*
 * Copyright (c) 2022 Salesforce, Inc.
 * All rights reserved.
 * SPDX-License-Identifier: BSD-3-Clause
 * For full license text, see the LICENSE.txt file in the repo root or https://opensource.org/licenses/BSD-3-Clause
 */
#include "time_helpers.h"

#include <cctype>
#include <cstdio>
#include <iostream>

#include "log.h"

int Time::GetTimezoneMinutes(const std::string& timezoneStr)
{
	// Expected format: "YYYY/MM/DD HH:MM:SS [+-]HHMM TZ"
	// The timezone sign is at index 20, digits at 21-24.
	if (timezoneStr.size() < 25)
	{
		WARN("Could not parse timezone from serverDate: '" << timezoneStr << "'. Defaulting to UTC.");
		return 0;
	}

	char c = timezoneStr[20];
	if ((c != '+' && c != '-') || !std::isdigit(static_cast<unsigned char>(timezoneStr[21])) || !std::isdigit(static_cast<unsigned char>(timezoneStr[22])) || !std::isdigit(static_cast<unsigned char>(timezoneStr[23])) || !std::isdigit(static_cast<unsigned char>(timezoneStr[24])))
	{
		WARN("Could not parse timezone from serverDate: '" << timezoneStr << "'. Defaulting to UTC.");
		return 0;
	}

	int sign = (c == '-') ? -1 : 1;
	int hours = (timezoneStr[21] - '0') * 10 + (timezoneStr[22] - '0');
	int minutes = (timezoneStr[23] - '0') * 10 + (timezoneStr[24] - '0');
	return sign * (hours * 60 + minutes);
}

namespace
{
bool IsLeapYear(int64_t year)
{
	return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

int DaysInMonth(int64_t year, int month)
{
	static const int days[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
	return (month == 2 && IsLeapYear(year)) ? 29 : days[month - 1];
}

// Days since 1970-01-01 for a proleptic Gregorian date (Howard Hinnant's algorithm).
int64_t DaysFromCivil(int64_t y, int64_t m, int64_t d)
{
	y -= m <= 2;
	const int64_t era = (y >= 0 ? y : y - 399) / 400;
	const int64_t yoe = y - era * 400;
	const int64_t doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
	const int64_t doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
	return era * 146097 + doe - 719468;
}

void CivilFromDays(int64_t z, int64_t& y, int& m, int& d)
{
	z += 719468;
	const int64_t era = (z >= 0 ? z : z - 146096) / 146097;
	const int64_t doe = z - era * 146097;
	const int64_t yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
	const int64_t doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
	const int64_t mp = (5 * doy + 2) / 153;
	d = (int)(doy - (153 * mp + 2) / 5 + 1);
	m = (int)(mp < 10 ? mp + 3 : mp - 9);
	y = yoe + era * 400 + (m <= 2);
}
}

bool Time::ParseUTCDate(const std::string& dateStr, int64_t& outTimestamp)
{
	if (dateStr.size() != 10 || dateStr[4] != '-' || dateStr[7] != '-')
	{
		return false;
	}
	for (size_t i = 0; i < dateStr.size(); i++)
	{
		if (i != 4 && i != 7 && !std::isdigit(static_cast<unsigned char>(dateStr[i])))
		{
			return false;
		}
	}

	const int64_t year = std::stoll(dateStr.substr(0, 4));
	const int month = std::stoi(dateStr.substr(5, 2));
	const int day = std::stoi(dateStr.substr(8, 2));
	if (year < 1970 || month < 1 || month > 12 || day < 1 || day > DaysInMonth(year, month))
	{
		return false;
	}

	outTimestamp = DaysFromCivil(year, month, day) * 86400;
	return true;
}

std::string Time::FormatPerforceDate(int64_t timestamp)
{
	int64_t days = timestamp / 86400;
	if (timestamp < 0 && timestamp % 86400 != 0)
	{
		days--;
	}
	int64_t year;
	int month, day;
	CivilFromDays(days, year, month, day);

	char buffer[32];
	std::snprintf(buffer, sizeof(buffer), "%04lld/%02d/%02d", (long long)year, month, day);
	return buffer;
}
