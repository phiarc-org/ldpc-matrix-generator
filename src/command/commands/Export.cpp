// =============================================================
// Copyright (c) 2026 PhiARC Inc
// Licensed under the Apache 2.0.
// https://github.com/phiarc-org/ldpc-matrix-generator
// =============================================================
// Path /src/command/commands/Export.cpp
// Export command.


#include <self/command/commands/Export.hpp>

namespace commands::export_
{
    void Register(CLI::App&, Arguments&)
    {}

    bool WasParsed(const CLI::App&)
    {
        return false;
    }

    void Run(const Arguments&)
    {}
}
