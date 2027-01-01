"""Run in Unreal Editor, once; never overwrite a pre-existing level."""
import unreal
path = "/Game/Maps/Graybox"
if unreal.EditorAssetLibrary.does_asset_exist(path):
    unreal.log("GRAYBOX_MAP_EXISTS")
else:
    unreal.EditorAssetLibrary.make_directory("/Game/Maps")
    subsystem = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
    if not subsystem.new_level(path, False):
        raise RuntimeError("Could not create graybox map")
    if not subsystem.save_current_level():
        raise RuntimeError("Could not save graybox map")
    unreal.log("GRAYBOX_MAP_CREATED")
