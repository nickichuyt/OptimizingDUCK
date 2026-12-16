using OptimizingDuck.Domain.Abstractions;
using OptimizingDuck.Domain.Conditions;
using OptimizingDuck.Domain.Optimizations.Models;
using OptimizingDuck.Domain.UI;
using OptimizingDuck.Services.System;
using OptimizationState = OptimizingDuck.Domain.UI.OptimizationState;

namespace OptimizingDuck.Test.TestDoubles;

public abstract class StubOptimization : IOptimization
{
    public virtual Guid Id { get; init; } = Guid.NewGuid();
    public virtual OptimizationRisk Risk { get; init; } = OptimizationRisk.Safe;
    public virtual string OptimizationKey { get; init; } = "TestOptimization";
    public virtual string Name { get; init; } = "Test Optimization";
    public virtual string ShortDescription { get; init; } = "Test optimization";
    public virtual OptimizationMetadata Metadata { get; init; } = OptimizationMetadata.Empty;
    public virtual OptimizationState State { get; set; } = new();
    public virtual Type? ConditionType { get; init; }
    public virtual ConditionResult ConditionResult { get; set; } = ConditionResult.Available;

    public virtual Task<bool?> IsSystemAtTargetAsync(
        SystemInfo snapshot,
        IReadOnlyDictionary<string, string>? appliedOptions = null,
        CancellationToken cancellationToken = default
    ) => Task.FromResult<bool?>(null);

    public abstract Task<ApplyResult> ApplyAsync(
        IProgress<ProcessingProgress> progress,
        OptimizationContext context
    );
}
