// Copyright 1998-2015 Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class StrategyGameEditorTarget : TargetRules
{
    public StrategyGameEditorTarget(TargetInfo Target)  : base(Target)
	{
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("StrategyGame");
	}

	//
	// TargetRules interface.
	//

    // public override void SetupBinaries(
    // 	TargetInfo Target,
    // 	ref List<UEBuildBinaryConfiguration> OutBuildBinaryConfigurations,
    // 	ref List<string> OutExtraModuleNames
    // 	)
    // {
    // 	OutExtraModuleNames.Add("StrategyGame");
    // }
 //    public override GUBPProjectOptions GUBP_IncludeProjectInPromotedBuild_EditorTypeOnly(UnrealTargetPlatform HostPlatform)
 //    {
 //        var Result = new GUBPProjectOptions();
 //        Result.bIsPromotable = true;
 //        return Result;
 //    }
}
