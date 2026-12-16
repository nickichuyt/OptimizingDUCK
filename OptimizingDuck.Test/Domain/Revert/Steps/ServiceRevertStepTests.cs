using Microsoft.Extensions.Logging.Abstractions;
using OptimizingDuck.Domain.Optimizations.Models.Services;
using OptimizingDuck.Domain.Revert.Steps;
using OptimizingDuck.Test.TestDoubles;

namespace OptimizingDuck.Test.Domain.Revert.Steps;

public class ServiceRevertStepTests
{
    [Fact]
    public async Task ExecuteAsync_MissingService_ReturnsTrueWithoutThrowing()
    {
        // A service that no longer exists has nothing to restore: revert must
        // succeed instead of throwing on the unverifiable query.
        var step = new ServiceRevertStep
        {
            ServiceName = $"OptimizingDuck_Test_Missing_{Guid.NewGuid():N}",
            OriginalStartupType = ServiceStartupType.Manual,
        };

        var result = await step.ExecuteAsync(TestShell.Context(), NullLogger.Instance);

        Assert.True(result);
    }
}
