using OptimizingDuck.Resources.Languages;
using OptimizingDuck.Services.Configuration;
using OptimizingDuck.Services.System;

namespace OptimizingDuck.Domain.Conditions;

/// <summary>Requires Windows 10 (build 10240 to 21999).</summary>
public sealed class Windows10Condition : ConditionBase
{
    public override ConditionResult Evaluate(SystemInfo snapshot) =>
        TryGetOsBuild(snapshot, out var build)
        && build is >= WindowsBuilds.Windows10 and < WindowsBuilds.Windows11
            ? ConditionResult.Available
            : ConditionResult.Unsupported(
                () => Loc.Instance["Condition.Windows10.Title"],
                () => Loc.Instance["Condition.Windows10.Description"]
            );
}
