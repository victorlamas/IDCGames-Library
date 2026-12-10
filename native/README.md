# Biblioteca nativa IDC Games

`runtimes/win-x64/native/IDCLib2.dll` es la biblioteca Windows x64 compilada en Release y firmada con Authenticode. El repositorio y el CDN contienen el mismo archivo.

```text
72818b14c62d8d4f7bb9d24f12529c24a59ffa9f7603a62dfd1936e5ddb65d6f
```

El [manifiesto](../runtimes/win-x64/native/manifest.json) registra la procedencia. La comprobación automática carga el binario y resuelve sus exports sin iniciar comunicación con el Launcher.

[Descargar IDCLib2.dll](https://download.idcgames.com/launcher/sdk/7.1.46/IDCLib2.dll) · [SHA-256 publicado](https://download.idcgames.com/launcher/sdk/7.1.46/IDCLib2.dll.sha256)

### OpenDLCs

Con el launcher 7.1.46 o posterior, llama a `_OpenDLCs(const wchar_t* requestId, const wchar_t* language)` después de validar al jugador. Usa la convención StdCall y cadenas UTF-16. El ID identifica la solicitud, admite de 1 a 127 caracteres ASCII alfanuméricos, punto, guion o guion bajo y debe ser único. Pasa un puntero nulo como idioma para usar la configuración del jugador. Un retorno `0` indica que la DLL envió la solicitud.

La notificación `DLCResult` (`0x834E0E5E`) incluye `requestId`, `gameId` y `status`. `paid` añade el `productId` del DLC. `closed` indica que el usuario cerró el overlay sin confirmación y `failed` incluye `error`. Refresca el acceso en Auth antes de conceder contenido. `_OpenShop` y `_ClosePurchase` siguen disponibles para su flujo habitual.

Para compilar las fuentes: abrir `IDCLib2/IDCLib2.sln` con Visual Studio y herramientas C++ de Windows; el proyecto original usa toolset v142. Seleccionar Release/x64, instalar el Windows SDK requerido por el proyecto o retargetearlo conscientemente. Revisar y probar cualquier binario recompilado antes de sustituir el distribuido y actualizar el manifiesto.

El código nativo heredado contiene buffers fijos y mecanismos de compatibilidad históricos. El wrapper aplica límites a sus entradas, pero no convierte el IPC local en un protocolo autenticado ni constituye una auditoría completa del código nativo. No cargar claves de servicios internos en esta biblioteca. El binario y las fuentes se publican con [licencia MIT](../LICENSE) y pueden redistribuirse con juegos comerciales; ver [avisos de terceros](../THIRD_PARTY_NOTICES.md).
