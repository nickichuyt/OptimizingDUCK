using OptimizingDuck.Resources.Languages;
using OptimizingDuck.Services.Configuration;
using OptimizingDuck.Services.System;

namespace OptimizingDuck.Domain.Conditions;

/// <summary>
///     Requires an N or KN edition (for example ProfessionalN or CoreKN) on Windows 10 1909 or
///     later, where the Media Feature Pack ships as an optional Windows capability.
/// </summary>
public sealed class WindowsNEditionCondition : ConditionBase
{
    public override ConditionResult Evaluate(SystemInfo snapshot) =>
        IsNEdition(snapshot.Windows.EditionId)
        && TryGetOsBuild(snapshot, out var build)
        && build >= WindowsBuilds.Windows10_1909
            ? ConditionResult.Available
            : ConditionResult.Unsupported(
                () => Loc.Instance["Condition.WindowsNEdition.Title"],
                () => Loc.Instance["Condition.WindowsNEdition.Description"]
            );

    // N and KN SKUs all end in an uppercase N (CoreN, ProfessionalN, EnterpriseGN, CoreKN).
    internal static bool IsNEdition(string? editionId) =>
        !string.IsNullOrEmpty(editionId) && editionId.EndsWith('N');
}
