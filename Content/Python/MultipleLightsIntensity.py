import unreal

multiplier = .6
actors = unreal.EditorLevelLibrary.get_selected_level_actors()

with unreal.ScopedEditorTransaction("Scale Light Intensities") as trans:
	for actor in actors:
		light_comp = actor.get_component_by_class(unreal.LightComponent)
		if light_comp:
		 current_intensity = light_comp.intensity
		 light_comp.set_editor_property("intensity", current_intensity * multiplier)