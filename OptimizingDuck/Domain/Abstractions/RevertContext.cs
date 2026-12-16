using Microsoft.Extensions.Logging;
using OptimizingDuck.Domain.Execution;
using OptimizingDuck.Services.System;
using OptimizingDuck.Services.System.Primitives;

namespace OptimizingDuck.Domain.Abstractions;

/// <summary>
/// Per-revert execution context carrying every capability a revert step needs.
/// </summary>
public sealed record RevertContext
{
    /// <summary>Changes observed during this revert attempt.</summary>
    internal ChangeSet Changes { get; init; } = new();

    /// <summary>Gets the shell execution service used to run shell-based compensation commands.</summary>
    public required ShellService Shell { get; init; }

    /// <summary>Gets the power plan service used to inspect and restore power schemes.</summary>
    public required PowerPlanService PowerPlans { get; init; }

    /// <summary>Gets the logger for recording provider diagnostic details during revert execution.</summary>
    public required ILogger Logger { get; init; }
}
