# Babichev-PipelineApp

ЛР 3. Газотранспортная сеть. C++17, Visual Studio, PowerShell.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\build.ps1
.\Babichev-PipelineApp.exe
```

Ввод с клавиатуры сохраняется в `log.txt`. Для повтора запуска передайте имя файла первым аргументом. Пример запуска с готовыми данными — `.\Babichev-PipelineApp.exe example.txt`.

Пункт 12 соединяет две КС по направлению от первой ко второй. Если свободной трубы нужного диаметра нет, программа запросит её данные. Пункт 13 освобождает трубу. Пункт 14 выводит порядок КС по алгоритму Кана или сообщает о цикле.
