/*
* Archivo de carga para el módulo Master Crafter
 */

// 1. Llamamos a la función de tu archivo MasterCrafter.cpp
void AddMasterCrafterScripts();

// 2. Función madre que el núcleo de AzerothCore buscará automáticamente.
// Si tu carpeta se llama "mod-master-crafter", la función DEBE llamarse así:
void Addmod_master_crafterScripts()
{
    AddMasterCrafterScripts();
}
