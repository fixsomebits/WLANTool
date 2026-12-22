// SPDX-License-Identifier: GPL-3.0-or-later
// WLANTool - command line mode
// Copyright (c) 2026 Markus Debus
#pragma once
#include <string>
#include <vector>

bool IsCliCommandLine(const std::vector<std::wstring>& args);
int  RunCli(const std::vector<std::wstring>& args);   // returns the exit code
