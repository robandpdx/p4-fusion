/*
 * Copyright (c) 2022 Salesforce, Inc.
 * All rights reserved.
 * SPDX-License-Identifier: BSD-3-Clause
 * For full license text, see the LICENSE.txt file in the repo root or https://opensource.org/licenses/BSD-3-Clause
 */
#pragma once

#include <vector>

#include "common.h"

#include "file_data.h"
#include "result.h"

// Collects the output of `p4 files`.
class FilesResult : public Result
{
private:
	std::vector<FileData> m_FileData;

public:
	std::vector<FileData>& GetFileData() { return m_FileData; }

	void OutputStat(StrDict* varList) override;
};
