/*
 * Copyright (c) 2022 Salesforce, Inc.
 * All rights reserved.
 * SPDX-License-Identifier: BSD-3-Clause
 * For full license text, see the LICENSE.txt file in the repo root or https://opensource.org/licenses/BSD-3-Clause
 */
#include "files_result.h"

void FilesResult::OutputStat(StrDict* varList)
{
	StrPtr* depotFile = varList->GetVar("depotFile");
	if (!depotFile)
	{
		return;
	}

	std::string depotFileStr = depotFile->Text();
	std::string revision = varList->GetVar("rev")->Text();
	std::string type = varList->GetVar("type")->Text();
	// Every listed revision is live content at the queried changelist, so it is
	// treated as an add regardless of the action that created it.
	std::string action = "add";

	m_FileData.push_back(FileData(depotFileStr, revision, action, type));
}
