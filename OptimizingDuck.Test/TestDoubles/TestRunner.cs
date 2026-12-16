using Microsoft.Extensions.Logging;
using Microsoft.Extensions.Logging.Abstractions;
using OptimizingDuck.Services.Optimization;
using OptimizingDuck.Services.Revert;
using OptimizingDuck.Services.System;
using OptimizingDuck.Services.System.Primitives;

namespace OptimizingDuck.Test.TestDoubles;

/// <summary>The run lifecycle as the application's graph builds it, logging nothing.</summary>
internal static class TestRunner
{
    /// <summary>Builds a run lifecycle over the given revert store.</summary>
    /// <param name="revertManager">The revert store the runs persist into.</param>
    /// <param name="logger">The logger the runs report to, or nothing when omitted.</param>
    /// <returns>The run lifecycle the application's graph would inject.</returns>
    internal static OperationRunner New(
        RevertManager? revertManager = null,
        ILogger<OperationRunner>? logger = null
    )
    {
        return new OperationRunner(
            revertManager
                ?? new RevertManager(
                    NullLogger<RevertManager>.Instance,
                    TestShell.New(),
                    new PowerPlanService(NullLogger<PowerPlanService>.Instance),
                    TimeProvider.System
                ),
            new SystemInfoService(NullLogger<SystemInfoService>.Instance),
            new StreamService(NullLogger<StreamService>.Instance),
            new ShellService(new ProcessRunner(120_000)),
            new PowerPlanService(NullLogger<PowerPlanService>.Instance),
            logger ?? NullLogger<OperationRunner>.Instance
        );
    }
}
