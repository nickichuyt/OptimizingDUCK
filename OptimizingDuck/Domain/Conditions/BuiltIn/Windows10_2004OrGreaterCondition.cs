using OptimizingDuck.Resources.Languages;
using OptimizingDuck.Services.Configuration;
using OptimizingDuck.Services.System;

namespace OptimizingDuck.Domain.Conditions;

/// <summary>
///     Requires Windows 10 2004 (build 19041) or later, the first build that ships WSL 2.
/// </summary>
public sealed class Windows10_2004OrGreaterCondition : ConditionBase
{
    public override ConditionResult Evaluate(SystemInfo snapshot) =>
        TryGetOsBuild(snapshot, out var build) && build >= WindowsBuilds.Windows10_2004
            ? ConditionResult.Available
            : ConditionResult.Unsupported(
                () => Loc.Instance["Condition.Windows10_2004.Title"],
                () => Loc.Instance["Condition.Windows10_2004.Description"]
            );
}
