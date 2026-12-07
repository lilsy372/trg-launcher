#include "localization.h"

#include <array>
#include <atomic>
#include <iterator>
#include <string>
#include <string_view>
#include <unordered_map>

namespace trg::hub {
namespace {

struct Entry {
  std::string_view en, pt, es, de;
};

constexpr Entry kTranslations[] = {
    {"The Incredible Hulk", "O Incrível Hulk", "El Increíble Hulk", "Der unglaubliche Hulk"},
    {"The Incredible Hulk: Gamma Reborn Launcher", "Launcher The Incredible Hulk: Gamma Reborn",
     "Launcher The Incredible Hulk: Gamma Reborn", "The Incredible Hulk: Gamma Reborn-Launcher"},
    {"A Windows PC recompilation of the Xbox 360 game The Incredible Hulk, built with ReXGlue. It requires your own "
     "compatible copy of the game. Compatibility across the full campaign is still being validated.",
     "Uma recompilação para PC do jogo The Incredible Hulk de Xbox 360, feita com ReXGlue. É necessário possuir uma "
     "cópia compatível do jogo. A compatibilidade com toda a campanha ainda está em validação.",
     "Una recompilación para PC del juego The Incredible Hulk de Xbox 360, creada con ReXGlue. Necesitas una copia "
     "compatible del juego. La compatibilidad con toda la campaña aún está en validación.",
     "Eine PC-Neuimplementierung des Xbox-360-Spiels The Incredible Hulk mit ReXGlue. Du benötigst eine kompatible "
     "Kopie des Spiels. Die Kompatibilität der gesamten Kampagne wird noch geprüft."},
    {"Home", "Início", "Inicio", "Startseite"},
    {"Settings", "Configurações", "Ajustes", "Einstellungen"},
    {"General", "Geral", "General", "Allgemein"},
    {"Language", "Idioma", "Idioma", "Sprache"},
    {"Choose the launcher's display language.", "Escolha o idioma da interface do launcher.",
     "Elige el idioma de la interfaz del launcher.", "Wähle die Sprache der Launcher-Oberfläche."},
    {"Updates", "Atualizações", "Actualizaciones", "Updates"},
    {"About", "Sobre", "Acerca de", "Info"},
    {"Version", "Versão", "Versión", "Version"},
    {"Fullscreen", "Tela cheia", "Pantalla completa", "Vollbild"},
    {"The launcher fills the screen. F11 switches at any time.",
     "O launcher ocupa a tela inteira. Pressione F11 para alternar.",
     "El launcher ocupa toda la pantalla. Pulsa F11 para cambiar.",
     "Der Launcher füllt den Bildschirm. Mit F11 kannst du jederzeit umschalten."},
    {"Windowed", "Em janela", "En ventana", "Fenster"},
    {"Interface sounds", "Sons da interface", "Sonidos de la interfaz", "Oberflächentöne"},
    {"Soft sounds as you move around the launcher.", "Sons discretos ao navegar pelo launcher.",
     "Sonidos suaves al navegar por el launcher.", "Leise Töne beim Navigieren im Launcher."},
    {"Install game updates by themselves", "Instalar atualizações dos jogos automaticamente",
     "Instalar actualizaciones de juegos automáticamente", "Spielupdates automatisch installieren"},
    {"New versions of the games download and install when the launcher starts.",
     "Novas versões dos jogos são baixadas e instaladas ao iniciar o launcher.",
     "Las nuevas versiones de los juegos se descargan e instalan al iniciar el launcher.",
     "Neue Spielversionen werden beim Start des Launchers heruntergeladen und installiert."},
    {"Install launcher updates by themselves", "Instalar atualizações do launcher automaticamente",
     "Instalar actualizaciones del launcher automáticamente", "Launcher-Updates automatisch installieren"},
    {"A new version of this launcher downloads when it starts, then it restarts into it.",
     "Uma nova versão do launcher é baixada ao iniciar e depois é aberta automaticamente.",
     "Al iniciar, se descarga una nueva versión del launcher y luego se reinicia con ella.",
     "Beim Start wird eine neue Launcher-Version geladen und anschließend gestartet."},
    {"Launcher updates are not configured for this build.", "As atualizações do launcher não estão configuradas "
     "nesta compilação.", "Las actualizaciones del launcher no están configuradas en esta versión.",
     "Launcher-Updates sind für diesen Build nicht eingerichtet."},
    {"Restart now", "Reiniciar agora", "Reiniciar ahora", "Jetzt neu starten"},
    {"Starts the new version of the launcher.", "Inicia a nova versão do launcher.",
     "Inicia la nueva versión del launcher.", "Startet die neue Launcher-Version."},
    {"Could not restart by itself. Close the launcher and start it again.",
     "Não foi possível reiniciar automaticamente. Feche o launcher e abra-o novamente.",
     "No se pudo reiniciar automáticamente. Cierra el launcher y vuelve a abrirlo.",
     "Der Neustart war nicht möglich. Schließe den Launcher und starte ihn erneut."},
    {"Check for updates", "Verificar atualizações", "Buscar actualizaciones", "Nach Updates suchen"},
    {"Looks for a new version of the launcher now.", "Procura uma nova versão do launcher agora.",
     "Busca una nueva versión del launcher.", "Sucht jetzt nach einer neuen Launcher-Version."},
    {"Looks for a new version now and installs it.", "Procura e instala uma nova versão agora.",
     "Busca e instala una nueva versión ahora.", "Sucht jetzt nach einer neuen Version und installiert sie."},
    {"Downloads the new launcher and puts it in place. Your games, saves and settings stay as they are.",
     "Baixa e instala o novo launcher. Seus jogos, saves e configurações serão mantidos.",
     "Descarga e instala el nuevo launcher. Tus juegos, partidas y ajustes se conservarán.",
     "Lädt den neuen Launcher herunter und installiert ihn. Spiele, Spielstände und Einstellungen bleiben erhalten."},
    {"Open the launcher folder", "Abrir a pasta do launcher", "Abrir la carpeta del launcher",
     "Launcher-Ordner öffnen"},
    {"Where the games, backups and cached art are kept.", "Pasta onde ficam os jogos, backups e artes em cache.",
     "Carpeta donde se guardan los juegos, las copias de seguridad y las imágenes en caché.",
     "Ordner für Spiele, Sicherungen und zwischengespeicherte Grafiken."},
    {"Game art", "Arte do jogo", "Imágenes del juego", "Spielgrafiken"},
    {"SteamGridDB", "SteamGridDB", "SteamGridDB", "SteamGridDB"},
    {"Play", "Jogar", "Jugar", "Spielen"},
    {"Download", "Baixar", "Descargar", "Herunterladen"},
    {"Download page", "Página de download", "Página de descarga", "Download-Seite"},
    {"Please wait", "Aguarde", "Espera", "Bitte warten"},
    {"Playing", "Jogando", "Jugando", "Wird gespielt"},
    {"Installing", "Instalando", "Instalando", "Wird installiert"},
    {"Checking", "Verificando", "Comprobando", "Wird geprüft"},
    {"Downloading", "Baixando", "Descargando", "Wird heruntergeladen"},
    {"Not installed", "Não instalado", "No instalado", "Nicht installiert"},
    {"Needs your disc", "Requer seu disco", "Necesita tu disco", "Deine Disc wird benötigt"},
    {"Needs your copy", "Requer sua cópia", "Necesita tu copia", "Deine Kopie wird benötigt"},
    {"Unsupported game version", "Versão do jogo incompatível", "Versión del juego no compatible",
     "Nicht unterstützte Spielversion"},
    {"Reinstall game files", "Reinstalar arquivos do jogo", "Reinstalar archivos del juego",
     "Spieldateien neu installieren"},
    {"Not on this PC yet", "Ainda não está neste PC", "Aún no está en este PC", "Noch nicht auf diesem PC"},
    {"Ready", "Pronto", "Listo", "Bereit"},
    {"Playing now", "Jogando agora", "Jugando ahora", "Wird gerade gespielt"},
    {"Ready to play", "Pronto para jogar", "Listo para jugar", "Spielbereit"},
    {"Installed", "Instalado", "Instalado", "Installiert"},
    {"Not downloaded", "Não baixado", "No descargado", "Nicht heruntergeladen"},
    {"Other TRG Projects", "Outros projetos TRG", "Otros proyectos de TRG", "Weitere TRG-Projekte"},
    {"more ports from TekRantGaming.", "outros ports da TekRantGaming.", "ports más de TekRantGaming.",
     "weitere Ports von TekRantGaming."},
    {"King Kong Recompiled installs right here.", "King Kong Recompiled é instalado por aqui.",
     "King Kong Recompiled se instala desde aquí.", "King Kong Recompiled wird hier installiert."},
    {"Exit", "Sair", "Salir", "Beenden"},
    {"Open", "Abrir", "Abrir", "Öffnen"},
    {"Select", "Selecionar", "Seleccionar", "Auswählen"},
    {"Back", "Voltar", "Atrás", "Zurück"},
    {"Change", "Alterar", "Cambiar", "Ändern"},
    {"Default", "Padrão", "Predeterminado", "Standard"},
    {"Section", "Seção", "Sección", "Abschnitt"},
    {"Switch game", "Trocar jogo", "Cambiar de juego", "Spiel wechseln"},
    {"Games", "Jogos", "Juegos", "Spiele"},
    {"Cancel download", "Cancelar download", "Cancelar descarga", "Download abbrechen"},
    {"Saves and install", "Saves e instalação", "Partidas e instalación", "Spielstände und Installation"},
    {"Achievements", "Conquistas", "Logros", "Erfolge"},
    {"Not yet", "Ainda não", "Aún no", "Noch nicht"},
    {"Install the game to see them.", "Instale o jogo para vê-las.", "Instala el juego para verlos.",
     "Installiere das Spiel, um sie zu sehen."},
    {"Start the game once to see them.", "Inicie o jogo uma vez para vê-las.",
     "Inicia el juego una vez para verlos.", "Starte das Spiel einmal, um sie zu sehen."},
    {"What's new", "Novidades", "Novedades", "Neuigkeiten"},
    {"Release notes", "Notas da versão", "Notas de la versión", "Versionshinweise"},
    {"Saves", "Saves", "Partidas", "Spielstände"},
    {"No backups", "Nenhum backup", "Sin copias de seguridad", "Keine Sicherungen"},
    {"Back up your saves from here.", "Faça backup dos seus saves por aqui.",
     "Haz una copia de seguridad de tus partidas aquí.", "Sichere deine Spielstände hier."},
    {"Your copy of the game", "Sua cópia do jogo", "Tu copia del juego", "Deine Spielkopie"},
    {"Your own disc", "Seu próprio disco", "Tu propio disco", "Deine eigene Disc"},
    {"Game", "Jogo", "Juego", "Spiel"},
    {"Made by", "Desenvolvido por", "Desarrollado por", "Entwickelt von"},
    {"Console", "Console", "Consola", "Konsole"},
    {"Region", "Região", "Región", "Region"},
    {"Title ID", "Title ID", "Title ID", "Title-ID"},
    {"Media ID", "Media ID", "Media ID", "Media-ID"},
    {"Disc version", "Versão do disco", "Versión del disco", "Disc-Version"},
    {"Game version", "Versão do jogo", "Versión del juego", "Spielversion"},
    {"Base version", "Versão base", "Versión base", "Basisversion"},
    {"Tested image", "Imagem testada", "Imagen probada", "Geprüftes Image"},
    {"Tested package", "Pacote testado", "Paquete probado", "Geprüftes Paket"},
    {"Image size", "Tamanho da imagem", "Tamaño de la imagen", "Imagegröße"},
    {"Package size", "Tamanho do pacote", "Tamaño del paquete", "Paketgröße"},
    {"Installed size", "Tamanho instalado", "Tamaño instalado", "Installierte Größe"},
    {"Supported disc", "Disco compatível", "Disco compatible", "Unterstützte Disc"},
    {"Supported package", "Pacote compatível", "Paquete compatible", "Unterstütztes Paket"},
    {"Use your own disc. The extracted default.xex must match the required title, version, base version, Media ID "
     "and SHA-256.",
     "Use seu próprio disco. O default.xex extraído deve corresponder ao título, à versão, à versão base, ao Media "
     "ID e ao SHA-256 exigidos.",
     "Usa tu propio disco. El default.xex extraído debe coincidir con el título, la versión, la versión base, el "
     "Media ID y el SHA-256 requeridos.",
     "Verwende deine eigene Disc. Die extrahierte default.xex muss mit Titel, Version, Basisversion, Media-ID und "
     "erforderlichem SHA-256 übereinstimmen."},
    {"Make the image (.iso) from your own disc. The title ID is checked.",
     "Crie a imagem (.iso) a partir do seu próprio disco. O Title ID será verificado.",
     "Crea la imagen (.iso) desde tu propio disco. Se comprobará el Title ID.",
     "Erstelle das Image (.iso) von deiner eigenen Disc. Die Title-ID wird geprüft."},
    {"Install", "Instalar", "Instalar", "Installieren"},
    {"Found on this PC: ", "Encontrado neste PC: ", "Encontrado en este PC: ", "Auf diesem PC gefunden: "},
    {"Looking for your copy on this PC...", "Procurando sua cópia neste PC...",
     "Buscando tu copia en este PC...", "Suche auf diesem PC nach deiner Kopie..."},
    {"Looking for your disc image on this PC...", "Procurando a imagem do disco neste PC...",
     "Buscando la imagen del disco en este PC...", "Suche auf diesem PC nach deinem Disc-Image..."},
    {"Still looking for others...", "Ainda procurando outros arquivos...",
     "Buscando otros archivos...", "Suche weiter nach anderen Dateien..."},
    {"Your copy of this game was not found on this PC. Choose it yourself below.",
     "Sua cópia do jogo não foi encontrada neste PC. Selecione-a abaixo.",
     "No se encontró tu copia del juego en este PC. Selecciónala abajo.",
     "Deine Spielkopie wurde auf diesem PC nicht gefunden. Wähle sie unten aus."},
    {"No disc image of this game was found on this PC. Choose it yourself below.",
     "Nenhuma imagem de disco foi encontrada neste PC. Selecione-a abaixo.",
     "No se encontró una imagen del disco en este PC. Selecciónala abajo.",
     "Auf diesem PC wurde kein Disc-Image gefunden. Wähle es unten aus."},
    {"Choose your disc image in the file window that opened.",
     "Selecione a imagem do disco na janela de arquivos aberta.",
     "Selecciona la imagen del disco en la ventana de archivos que se abrió.",
     "Wähle das Disc-Image im geöffneten Dateifenster aus."},
    {"Choose your copy of the game in the file window that opened.",
     "Selecione sua cópia do jogo na janela de arquivos aberta.",
     "Selecciona tu copia del juego en la ventana de archivos que se abrió.",
     "Wähle deine Spielkopie im geöffneten Dateifenster aus."},
    {"Show the file window", "Mostrar janela de arquivos", "Mostrar ventana de archivos", "Dateifenster anzeigen"},
    {"Brings the file window to the front, in case it opened behind.",
     "Traz a janela de arquivos para frente caso ela tenha aberto atrás do launcher.",
     "Trae al frente la ventana de archivos si se abrió detrás del launcher.",
     "Bringt das Dateifenster nach vorn, falls es hinter dem Launcher geöffnet wurde."},
    {"Choose disc image", "Selecionar imagem do disco", "Elegir imagen del disco", "Disc-Image auswählen"},
    {"Pick the .iso file, or drop it on this window.", "Selecione o arquivo .iso ou arraste-o para esta janela.",
     "Elige el archivo .iso o arrástralo a esta ventana.", "Wähle die .iso-Datei aus oder ziehe sie in dieses Fenster."},
    {"Choose extracted game folder", "Selecionar pasta extraída do jogo",
     "Elegir carpeta del juego extraído", "Ordner mit extrahiertem Spiel auswählen"},
    {"Select an extracted folder containing default.xex and game data.",
     "Selecione uma pasta extraída que contenha default.xex e os dados do jogo.",
     "Selecciona una carpeta extraída que contenga default.xex y los datos del juego.",
     "Wähle einen extrahierten Ordner mit default.xex und Spieldaten aus."},
    {"Search again", "Pesquisar novamente", "Buscar de nuevo", "Erneut suchen"},
    {"Looks through this PC for disc images again.", "Procura imagens de disco neste PC novamente.",
     "Vuelve a buscar imágenes de disco en este PC.", "Sucht erneut auf diesem PC nach Disc-Images."},
    {"Looks through this PC for your copy again.", "Procura sua cópia neste PC novamente.",
     "Vuelve a buscar tu copia en este PC.", "Sucht erneut auf diesem PC nach deiner Kopie."},
    {"Cancel", "Cancelar", "Cancelar", "Abbrechen"},
    {"Stops the install. Nothing is left half done.", "Interrompe a instalação sem deixar arquivos pela metade.",
     "Detiene la instalación sin dejar archivos a medias.", "Bricht die Installation ab, ohne unvollständige Dateien zu hinterlassen."},
    {"You can leave this screen: the install carries on and the game is ready when it finishes.",
     "Você pode sair desta tela: a instalação continuará e o jogo estará pronto ao terminar.",
     "Puedes salir de esta pantalla: la instalación continuará y el juego estará listo al terminar.",
     "Du kannst diesen Bildschirm verlassen: Die Installation läuft weiter und das Spiel ist danach bereit."},
    {"Choose an .iso made from your own The Incredible Hulk disc, or a folder where you already extracted that disc. "
     "The launcher checks the XEX and required data files before completing the install. Nothing from the game comes "
     "with the launcher.",
     "Selecione um .iso criado a partir do seu disco de The Incredible Hulk ou uma pasta onde ele já foi extraído. "
     "O launcher verifica o XEX e os arquivos de dados necessários antes de concluir a instalação. O jogo não vem "
     "incluído no launcher.",
     "Selecciona un .iso creado desde tu disco de The Incredible Hulk o una carpeta donde ya lo hayas extraído. "
     "El launcher verifica el XEX y los archivos necesarios antes de completar la instalación. El juego no viene "
     "incluido.",
     "Wähle ein .iso deiner The Incredible Hulk-Disc oder einen Ordner, in den du sie bereits entpackt hast. Der "
     "Launcher prüft XEX und benötigte Dateien vor Abschluss der Installation. Das Spiel ist nicht enthalten."},
    {"Back up saves", "Fazer backup dos saves", "Crear copia de seguridad", "Spielstände sichern"},
    {"Makes a zip of your saves in the backups folder.", "Cria um arquivo ZIP dos saves na pasta de backups.",
     "Crea un archivo ZIP de tus partidas en la carpeta de copias de seguridad.",
     "Erstellt eine ZIP-Datei deiner Spielstände im Sicherungsordner."},
    {"Back up now", "Fazer backup agora", "Crear copia ahora", "Jetzt sichern"},
    {"Backing up", "Criando backup", "Creando copia", "Sicherung wird erstellt"},
    {"Puts this backup in place of your saves. Your current saves are backed up first.",
     "Substitui seus saves por este backup. Os saves atuais serão salvos antes.",
     "Reemplaza tus partidas con esta copia. Primero se guardarán las partidas actuales.",
     "Ersetzt deine Spielstände durch diese Sicherung. Die aktuellen werden vorher gesichert."},
    {"Restore", "Restaurar", "Restaurar", "Wiederherstellen"},
    {"Restore this backup?", "Restaurar este backup?", "¿Restaurar esta copia?", "Diese Sicherung wiederherstellen?"},
    {"Your current saves are backed up first, so you can go back.",
     "Seus saves atuais serão salvos primeiro, para que você possa voltar atrás.",
     "Primero se guardarán tus partidas actuales para que puedas volver atrás.",
     "Deine aktuellen Spielstände werden zuerst gesichert, damit du zurückwechseln kannst."},
    {"Restoring", "Restaurando", "Restaurando", "Wird wiederhergestellt"},
    {"Open the save folder", "Abrir pasta dos saves", "Abrir carpeta de partidas", "Spielstandordner öffnen"},
    {"Where the game keeps your profile, saves and achievements.",
     "Onde o jogo guarda seu perfil, saves e conquistas.",
     "Donde el juego guarda tu perfil, partidas y logros.", "Ordner für Profil, Spielstände und Erfolge des Spiels."},
    {"Open the backups folder", "Abrir pasta de backups", "Abrir carpeta de copias", "Sicherungsordner öffnen"},
    {"Your save backups.", "Seus backups de saves.", "Tus copias de seguridad.", "Deine Spielstandsicherungen."},
    {"Delete saves", "Excluir saves", "Eliminar partidas", "Spielstände löschen"},
    {"Removes your saves. A backup is made first.", "Remove seus saves. Um backup será feito antes.",
     "Elimina tus partidas. Primero se creará una copia de seguridad.", "Löscht deine Spielstände. Zuvor wird eine Sicherung erstellt."},
    {"Delete your saves?", "Excluir seus saves?", "¿Eliminar tus partidas?", "Spielstände löschen?"},
    {"A backup is made first, so you can restore them later.",
     "Um backup será feito antes para que você possa restaurá-los depois.",
     "Primero se creará una copia para que puedas restaurarlas más tarde.",
     "Zuvor wird eine Sicherung erstellt, damit du sie später wiederherstellen kannst."},
    {"Deleting saves", "Excluindo saves", "Eliminando partidas", "Spielstände werden gelöscht"},
    {"INSTALL", "INSTALAÇÃO", "INSTALACIÓN", "INSTALLATION"},
    {"Open the game folder", "Abrir pasta do jogo", "Abrir carpeta del juego", "Spielordner öffnen"},
    {"The game's program files and the files from your disc.",
     "Arquivos do programa e arquivos copiados do seu disco.",
     "Archivos del programa y los copiados desde tu disco.",
     "Programmdateien und Dateien von deiner Disc."},
    {"The game's program files and the files from your copy.",
     "Arquivos do programa e arquivos copiados da sua cópia.",
     "Archivos del programa y los copiados desde tu copia.",
     "Programmdateien und Dateien aus deiner Kopie."},
    {"Reinstall from disc", "Reinstalar pelo disco", "Reinstalar desde el disco", "Von Disc neu installieren"},
    {"Reinstall from your copy", "Reinstalar pela sua cópia", "Reinstalar desde tu copia",
     "Aus deiner Kopie neu installieren"},
    {"Copies the game files from your disc image again.", "Copia novamente os arquivos da imagem do disco.",
     "Vuelve a copiar los archivos desde la imagen del disco.",
     "Kopiert die Spieldateien erneut von deinem Disc-Image."},
    {"Copies the game files from your package again.", "Copia novamente os arquivos do pacote do jogo.",
     "Vuelve a copiar los archivos desde tu paquete.", "Kopiert die Spieldateien erneut aus deinem Paket."},
    {"Remove game", "Remover jogo", "Eliminar juego", "Spiel entfernen"},
    {"Deletes the game from this PC. Your saves and backups stay.",
     "Remove o jogo deste PC. Seus saves e backups serão mantidos.",
     "Elimina el juego de este PC. Tus partidas y copias se conservan.",
     "Entfernt das Spiel von diesem PC. Spielstände und Sicherungen bleiben erhalten."},
    {"Remove", "Remover", "Eliminar", "Entfernen"},
    {"Remove ", "Remover ", "Eliminar ", "Entfernen "},
    {"The game is deleted from this PC. Your saves and backups are kept.",
     "O jogo será removido deste PC. Seus saves e backups serão mantidos.",
     "El juego se eliminará de este PC. Tus partidas y copias se conservarán.",
     "Das Spiel wird von diesem PC entfernt. Spielstände und Sicherungen bleiben erhalten."},
    {"Updates are not configured for this launcher build.", "As atualizações não estão configuradas nesta compilação.",
     "Las actualizaciones no están configuradas en esta versión.", "Updates sind für diesen Launcher-Build nicht eingerichtet."},
    {"What is new in each version, on GitHub.", "Veja no GitHub as novidades de cada versão.",
     "Consulta en GitHub las novedades de cada versión.", "Neuigkeiten zu jeder Version auf GitHub."},
    {"Releases from", "Versões publicadas em", "Versiones publicadas en", "Veröffentlichungen von"},
    {"Xbox 360 title ID", "Title ID do Xbox 360", "Title ID de Xbox 360", "Xbox-360-Title-ID"},
    {"Disc image", "Imagem de disco", "Imagen de disco", "Disc-Image"},
    {"Package", "Pacote", "Paquete", "Paket"},
    {"Settings file", "Arquivo de configurações", "Archivo de ajustes", "Einstellungsdatei"},
    {"Reset all settings", "Redefinir todas as configurações", "Restablecer todos los ajustes",
     "Alle Einstellungen zurücksetzen"},
    {"Puts every setting of this game back to how it started.",
     "Restaura todas as configurações do jogo para os valores iniciais.",
     "Restablece todos los ajustes del juego a sus valores iniciales.",
     "Setzt alle Spieleinstellungen auf ihre Anfangswerte zurück."},
    {"Reset all settings?", "Redefinir todas as configurações?", "¿Restablecer todos los ajustes?",
     "Alle Einstellungen zurücksetzen?"},
    {"Reset", "Redefinir", "Restablecer", "Zurücksetzen"},
    {"Audio", "Áudio", "Audio", "Audio"},
    {"Mute", "Silenciar", "Silenciar", "Stummschalten"},
    {"Turns all game sound off.", "Desativa todos os sons do jogo.", "Desactiva todo el sonido del juego.",
     "Schaltet den gesamten Spielton aus."},
    {"Install the game to see its achievements.", "Instale o jogo para ver as conquistas.",
     "Instala el juego para ver sus logros.", "Installiere das Spiel, um Erfolge zu sehen."},
    {"NOTIFICATIONS", "NOTIFICAÇÕES", "NOTIFICACIONES", "BENACHRICHTIGUNGEN"},
    {"Notifications", "Notificações", "Notificaciones", "Benachrichtigungen"},
    {"A pop up when you unlock an achievement in game.", "Uma janela exibida ao desbloquear uma conquista.",
     "Una ventana emergente al desbloquear un logro.", "Ein Hinweis beim Freischalten eines Erfolgs."},
    {"Sound", "Som", "Sonido", "Ton"},
    {"The chime that plays with each pop up.", "O som tocado em cada notificação.",
     "El sonido de cada notificación.", "Der Klang bei jeder Benachrichtigung."},
    {"Volume", "Volume", "Volumen", "Lautstärke"},
    {"How loud the chime is.", "Volume do som da notificação.", "Volumen del sonido de notificación.",
     "Lautstärke des Benachrichtigungstons."},
    {"Test notification", "Testar notificação", "Probar notificación", "Benachrichtigung testen"},
    {"Shows a sample notification right now, with the chime.", "Mostra uma notificação de teste com o som.",
     "Muestra una notificación de prueba con sonido.", "Zeigt jetzt eine Beispielbenachrichtigung mit Ton."},
    {"Notifications are off. Switch them on to see the test.",
     "As notificações estão desativadas. Ative-as para ver o teste.",
     "Las notificaciones están desactivadas. Actívalas para ver la prueba.",
     "Benachrichtigungen sind ausgeschaltet. Aktiviere sie für den Test."},
    {"Test achievement", "Conquista de teste", "Logro de prueba", "Test-Erfolg"},
    {"ACHIEVEMENTS", "CONQUISTAS", "LOGROS", "ERFOLGE"},
    {"KEYS", "TECLAS", "TECLAS", "TASTEN"},
    {"Keyboard and mouse", "Teclado e mouse", "Teclado y ratón", "Tastatur und Maus"},
    {"Play with the keyboard and mouse instead of a controller.",
     "Jogue com teclado e mouse em vez de um controle.",
     "Juega con teclado y ratón en lugar de un mando.", "Spiele mit Tastatur und Maus statt mit einem Controller."},
    {"Mouse look", "Câmera pelo mouse", "Cámara con ratón", "Mausblick"},
    {"The mouse turns the camera. Off: the look keys do.",
     "O mouse controla a câmera. Desativado: use as teclas de câmera.",
     "El ratón mueve la cámara. Desactivado: la controlan las teclas.",
     "Die Maus bewegt die Kamera. Aus: Die Blicktasten übernehmen."},
    {"Mouse sensitivity", "Sensibilidade do mouse", "Sensibilidad del ratón", "Mausempfindlichkeit"},
    {"How fast the mouse turns the camera.", "Velocidade com que o mouse move a câmera.",
     "Velocidad a la que el ratón mueve la cámara.", "Wie schnell die Maus die Kamera bewegt."},
    {"Invert mouse up and down", "Inverter eixo vertical do mouse", "Invertir eje vertical del ratón",
     "Mausbewegung nach oben und unten umkehren"},
    {"Moving the mouse up looks down.", "Mover o mouse para cima faz a câmera olhar para baixo.",
     "Mover el ratón hacia arriba hace que la cámara mire hacia abajo.",
     "Eine Mausbewegung nach oben lässt die Kamera nach unten blicken."},
    {"Reset keys", "Redefinir teclas", "Restablecer teclas", "Tasten zurücksetzen"},
    {"Puts every key back to how it started.", "Restaura todas as teclas para os valores iniciais.",
     "Restablece todas las teclas a sus valores iniciales.", "Setzt alle Tasten auf ihre Anfangswerte zurück."},
    {"Reset keys?", "Redefinir teclas?", "¿Restablecer teclas?", "Tasten zurücksetzen?"},
    {"Every key goes back to how it started.", "Todas as teclas voltarão aos valores iniciais.",
     "Todas las teclas volverán a sus valores iniciales.", "Alle Tasten werden auf ihre Anfangswerte zurückgesetzt."},
    {"Display", "Tela", "Pantalla", "Anzeige"},
    {"Window mode", "Modo de janela", "Modo de ventana", "Fenstermodus"},
    {"Fullscreen fills your screen. Windowed opens a window you can move and resize.",
     "Tela cheia ocupa todo o monitor. O modo janela permite mover e redimensionar a janela.",
     "Pantalla completa ocupa el monitor. El modo ventana permite mover y cambiar el tamaño de la ventana.",
     "Vollbild füllt den Bildschirm. Im Fenstermodus kannst du das Fenster verschieben und skalieren."},
    {"Your screen", "Sua tela", "Tu pantalla", "Dein Bildschirm"},
    {"Resolution", "Resolução", "Resolución", "Auflösung"},
    {"Automatic", "Automática", "Automática", "Automatisch"},
    {"Window size", "Tamanho da janela", "Tamaño de ventana", "Fenstergröße"},
    {"Monitor", "Monitor", "Monitor", "Monitor"},
    {"Main", "Principal", "Principal", "Haupt"},
    {"Second", "Segundo", "Segundo", "Zweiter"},
    {"Third", "Terceiro", "Tercero", "Dritter"},
    {"Fourth", "Quarto", "Cuarto", "Vierter"},
    {"Vertical sync", "Sincronização vertical", "Sincronización vertical", "Vertikale Synchronisierung"},
    {"Matches the picture to your screen and stops tearing.",
     "Sincroniza a imagem com a tela e evita cortes na imagem.",
     "Sincroniza la imagen con la pantalla y evita desgarros.",
     "Synchronisiert das Bild mit dem Bildschirm und verhindert Tearing."},
    {"Frame rate", "Taxa de quadros", "Frecuencia de fotogramas", "Bildrate"},
    {"No limit", "Sem limite", "Sin límite", "Unbegrenzt"},
    {"Keep the original shape", "Manter proporção original", "Mantener la proporción original",
     "Originales Seitenverhältnis beibehalten"},
    {"Graphics", "Gráficos", "Gráficos", "Grafik"},
    {"Upscaler", "Upscaler", "Reescalado", "Upscaler"},
    {"Off", "Desativado", "Desactivado", "Aus"},
    {"AMD FSR 1", "AMD FSR 1", "AMD FSR 1", "AMD FSR 1"},
    {"NVIDIA NIS", "NVIDIA NIS", "NVIDIA NIS", "NVIDIA NIS"},
    {"Upscaler mode", "Modo do upscaler", "Modo de reescalado", "Upscaler-Modus"},
    {"Native", "Nativo", "Nativo", "Nativ"},
    {"Quality", "Qualidade", "Calidad", "Qualität"},
    {"Balanced", "Equilibrado", "Equilibrado", "Ausgewogen"},
    {"Performance", "Desempenho", "Rendimiento", "Leistung"},
    {"Render resolution", "Resolução de renderização", "Resolución de renderizado", "Renderauflösung"},
    {"Original (720p)", "Original (720p)", "Original (720p)", "Original (720p)"},
    {"Anti aliasing", "Antisserrilhamento", "Antialiasing", "Kantenglättung"},
    {"FXAA", "FXAA", "FXAA", "FXAA"},
    {"FXAA strong", "FXAA forte", "FXAA intenso", "FXAA stark"},
    {"Texture filtering", "Filtragem de textura", "Filtrado de texturas", "Texturfilterung"},
    {"Original", "Original", "Original", "Original"},
    {"Controller", "Controle", "Mando", "Controller"},
    {"Invert horizontal", "Inverter horizontalmente", "Invertir horizontalmente", "Horizontal umkehren"},
    {"Invert vertical", "Inverter verticalmente", "Invertir verticalmente", "Vertikal umkehren"},
    {"Camera sensitivity", "Sensibilidade da câmera", "Sensibilidad de la cámara", "Kameraempfindlichkeit"},
    {"Stick deadzone", "Zona morta do analógico", "Zona muerta del stick", "Totzone des Sticks"},
    {"Vibration", "Vibração", "Vibración", "Vibration"},
    {"BUTTON REMAPPING", "MAPEAMENTO DE BOTÕES", "ASIGNACIÓN DE BOTONES", "TASTENBELEGUNG"},
    {"What the game sees when you press this button.", "A ação reconhecida pelo jogo ao pressionar este botão.",
     "La acción que reconoce el juego al pulsar este botón.", "Die Aktion, die das Spiel bei dieser Taste erkennt."},
    {"Done.", "Concluído.", "Hecho.", "Fertig."},
    {"A game is already running.", "Já há um jogo em execução.", "Ya hay un juego en ejecución.",
     "Ein Spiel läuft bereits."},
    {"Please wait until the download finishes.", "Aguarde o término do download.",
     "Espera a que termine la descarga.", "Warte, bis der Download abgeschlossen ist."},
    {"The Windows Documents folder for game data could not be located.",
     "Não foi possível localizar a pasta Documentos do Windows para os dados do jogo.",
     "No se pudo encontrar la carpeta Documentos de Windows para los datos del juego.",
     "Der Windows-Dokumenteordner für Spieldaten konnte nicht gefunden werden."},
    {"The installed game data cannot be started: ", "Não foi possível iniciar os dados instalados do jogo: ",
     "No se pueden iniciar los datos instalados del juego: ", "Die installierten Spieldaten können nicht gestartet werden: "},
    {"The runtime is incomplete; required file is missing: ", "O runtime está incompleto; falta o arquivo obrigatório: ",
     "El runtime está incompleto; falta el archivo requerido: ", "Die Laufzeitumgebung ist unvollständig; erforderliche Datei fehlt: "},
    {"Could not prepare ", "Não foi possível preparar ", "No se pudo preparar ", "Vorbereitung fehlgeschlagen: "},
    {"Cancelled.", "Cancelado.", "Cancelado.", "Abgebrochen."},
    {"Steam", "Steam", "Steam", "Steam"},
    {"Open Steam", "Abrir Steam", "Abrir Steam", "Steam öffnen"},
    {"Add to Steam", "Adicionar à Steam", "Añadir a Steam", "Zu Steam hinzufügen"},
    {"Add to Steam?", "Adicionar à Steam?", "¿Añadir a Steam?", "Zu Steam hinzufügen?"},
    {"Getting the artwork", "Obtendo as imagens", "Obteniendo las imágenes", "Grafiken werden geladen"},
    {"Waiting for Steam to close", "Aguardando o fechamento da Steam", "Esperando a que Steam se cierre",
     "Warte, bis Steam geschlossen ist"},
    {"Adding to your library", "Adicionando à sua biblioteca", "Añadiendo a tu biblioteca",
     "Wird deiner Bibliothek hinzugefügt"},
    {"Opening Steam again", "Abrindo a Steam novamente", "Abriendo Steam de nuevo", "Steam wird erneut geöffnet"},
    {"Steam wasn't found on this PC, or nobody has signed in to it yet.",
     "A Steam não foi encontrada neste PC ou ninguém entrou na conta.",
     "No se encontró Steam en este PC o nadie ha iniciado sesión.",
     "Steam wurde auf diesem PC nicht gefunden oder niemand ist angemeldet."},
    {"Close Steam and add", "Fechar Steam e adicionar", "Cerrar Steam y añadir", "Steam schließen und hinzufügen"},
    {"View on GitHub", "Ver no GitHub", "Ver en GitHub", "Auf GitHub ansehen"},
    {"Could not reach GitHub. Check your internet connection.", "Não foi possível acessar o GitHub. Verifique sua conexão.",
     "No se pudo acceder a GitHub. Comprueba tu conexión a Internet.",
     "GitHub konnte nicht erreicht werden. Prüfe deine Internetverbindung."},
    {"Loading...", "Carregando...", "Cargando...", "Wird geladen..."},
    {"Stable channel", "Canal estável", "Canal estable", "Stabiler Kanal"},
    {"Can be installed", "Pode ser instalado", "Se puede instalar", "Kann installiert werden"},
    {"Installed in this collection. Its own launcher keeps it up to date.",
     "Instalado nesta coleção. O launcher próprio mantém o projeto atualizado.",
     "Instalado en esta colección. Su launcher lo mantiene actualizado.",
     "In dieser Sammlung installiert. Der eigene Launcher hält es aktuell."},
    {"Installs the newest stable version into this collection.",
     "Instala a versão estável mais recente nesta coleção.",
     "Instala la versión estable más reciente en esta colección.",
     "Installiert die neueste stabile Version in dieser Sammlung."},
    {"Download page opens the project's newest release on GitHub.",
     "A página de download abre a versão mais recente do projeto no GitHub.",
     "La página de descarga abre la versión más reciente del proyecto en GitHub.",
     "Die Download-Seite öffnet die neueste Veröffentlichung des Projekts auf GitHub."},
    {"Press the key or mouse button to use. Esc, or B on the controller, cancels.",
     "Pressione a tecla ou o botão do mouse que deseja usar. Esc ou B no controle cancela.",
     "Pulsa la tecla o el botón del ratón que quieras usar. Esc o B en el mando cancela.",
     "Drücke die gewünschte Taste oder Maustaste. Esc oder B auf dem Controller bricht ab."},
    {"Press A, or click, then press the key to use.", "Pressione A ou clique e depois pressione a tecla desejada.",
     "Pulsa A o haz clic y luego pulsa la tecla que quieras usar.",
     "Drücke A oder klicke und anschließend die gewünschte Taste."},
    {"Custom", "Personalizado", "Personalizado", "Benutzerdefiniert"},
    {"Coming back here", "Como voltar ao launcher", "Cómo volver al launcher", "Zum Launcher zurückkehren"},
    {"To come back to the launcher while you play, hold Back and Start together on the controller for a few seconds. "
     "The game keeps running while the launcher is open.",
     "Para voltar ao launcher durante o jogo, mantenha Voltar e Start pressionados ao mesmo tempo por alguns "
     "segundos. O jogo continuará em execução.",
     "Para volver al launcher mientras juegas, mantén pulsados Atrás e Inicio a la vez durante unos segundos. "
     "El juego seguirá en ejecución.",
     "Um während des Spiels zum Launcher zurückzukehren, halte Zurück und Start einige Sekunden gleichzeitig "
     "gedrückt. Das Spiel läuft weiter."},
    {"Play, and don't show this again", "Jogar e não mostrar novamente", "Jugar y no volver a mostrar",
     "Spielen und nicht mehr anzeigen"},
    {"Start", "Iniciar", "Inicio", "Start"},
    {"Achievements unlocked", "Conquistas desbloqueadas", "Logros desbloqueados", "Erfolge freigeschaltet"},
    {"Achievement unlocked", "Conquista desbloqueada", "Logro desbloqueado", "Erfolg freigeschaltet"},
    {"Some game art could not be downloaded; it is tried again next time.",
     "Não foi possível baixar algumas imagens do jogo; haverá uma nova tentativa na próxima vez.",
     "No se pudieron descargar algunas imágenes del juego; se volverá a intentar la próxima vez.",
     "Einige Spielgrafiken konnten nicht geladen werden; beim nächsten Start wird es erneut versucht."},
    {"Custom background could not be loaded; remove hero-local.png to restore cached art.",
     "Não foi possível carregar o fundo personalizado; remova hero-local.png para restaurar a imagem em cache.",
     "No se pudo cargar el fondo personalizado; elimina hero-local.png para restaurar la imagen en caché.",
     "Der benutzerdefinierte Hintergrund konnte nicht geladen werden; entferne hero-local.png, um die Grafik aus dem Cache wiederherzustellen."},
};

std::atomic<unsigned> g_language{1};

unsigned LanguageIndex() { return g_language.load(std::memory_order_relaxed); }

const std::unordered_map<std::string_view, const Entry*>& TranslationIndex() {
  static const auto index = [] {
    std::unordered_map<std::string_view, const Entry*> out;
    out.reserve(std::size(kTranslations));
    for (const Entry& entry : kTranslations) out.emplace(entry.en, &entry);
    return out;
  }();
  return index;
}

std::string_view Localized(const Entry& e, unsigned language) {
  switch (language) {
    case 0: return e.en;
    case 1: return e.pt;
    case 2: return e.es;
    case 3: return e.de;
    default: return e.pt;
  }
}

struct Prefix {
  std::string_view en, pt, es, de;
};

constexpr Prefix kPrefixes[] = {
    {"Downloading version ", "Baixando a versão ", "Descargando la versión ", "Version wird heruntergeladen: "},
    {"Install version ", "Instalar a versão ", "Instalar la versión ", "Version installieren: "},
    {"Found on this PC: ", "Encontrado neste PC: ", "Encontrado en este PC: ", "Auf diesem PC gefunden: "},
    {"The installed game data cannot be started: ", "Não foi possível iniciar os dados instalados do jogo: ",
     "No se pueden iniciar los datos instalados del juego: ", "Installierte Spieldaten können nicht gestartet werden: "},
    {"The runtime is incomplete; required file is missing: ", "O runtime está incompleto; falta o arquivo obrigatório: ",
     "El runtime está incompleto; falta el archivo requerido: ", "Die Laufzeitumgebung ist unvollständig; erforderliche Datei fehlt: "},
    {"Please wait until ", "Aguarde até que ", "Espera a que ", "Bitte warte, bis "},
    {"Could not prepare ", "Não foi possível preparar ", "No se pudo preparar ", "Vorbereitung fehlgeschlagen: "},
    {"Backup from ", "Backup de ", "Copia del ", "Sicherung vom "},
    {"Last backup ", "Último backup ", "Última copia ", "Letzte Sicherung "},
    {"Updated ", "Atualizado em ", "Actualizado el ", "Aktualisiert "},
    {"Press a key for ", "Pressione uma tecla para ", "Pulsa una tecla para ", "Drücke eine Taste für "},
    {"Remove ", "Remover ", "Eliminar ", "Entfernen "},
    {"Downloading", "Baixando", "Descargando", "Wird heruntergeladen"},
    {"Installing", "Instalando", "Instalando", "Wird installiert"},
    {"Checking", "Verificando", "Comprobando", "Wird geprüft"},
    {"Version ", "Versão ", "Versión ", "Version "},
};

std::string TranslateDynamic(std::string_view text, unsigned language) {
  constexpr std::string_view wait_prefix = "Please wait until ";
  if (text.size() >= wait_prefix.size() && text.compare(0, wait_prefix.size(), wait_prefix) == 0) {
    constexpr std::string_view suffix = " finishes.";
    if (text.size() >= suffix.size() && text.compare(text.size() - suffix.size(), suffix.size(), suffix) == 0) {
      const std::string_view task = text.substr(wait_prefix.size(), text.size() - wait_prefix.size() - suffix.size());
      if (language == 1) return "Aguarde até que " + std::string(task) + " termine.";
      if (language == 2) return "Espera a que " + std::string(task) + " termine.";
      if (language == 3) return "Bitte warte, bis " + std::string(task) + " abgeschlossen ist.";
    }
  }
  constexpr std::string_view release_suffix = " release notes";
  if (text.compare(0, 8, "Version ") == 0 && text.size() >= 8 + release_suffix.size() &&
      text.compare(text.size() - release_suffix.size(), release_suffix.size(), release_suffix) == 0) {
    const std::string_view version = text.substr(8, text.size() - 8 - release_suffix.size());
    if (language == 1) return "Notas da versão " + std::string(version);
    if (language == 2) return "Notas de la versión " + std::string(version);
    if (language == 3) return "Versionshinweise " + std::string(version);
  }
  for (const Prefix& prefix : kPrefixes) {
    if (text.size() < prefix.en.size() || text.compare(0, prefix.en.size(), prefix.en) != 0) continue;
    const std::string_view localized = language == 1 ? prefix.pt : language == 2 ? prefix.es : prefix.de;
    return std::string(localized) + std::string(text.substr(prefix.en.size()));
  }
  return std::string(text);
}

}  // namespace

void SetLanguage(std::string_view language) {
  unsigned index = 1;
  if (language == "en") index = 0;
  else if (language == "es") index = 2;
  else if (language == "de") index = 3;
  g_language.store(index, std::memory_order_relaxed);
}

std::string Translate(std::string_view text) {
  const unsigned language = LanguageIndex();
  if (language == 0 || text.empty()) return std::string(text);
  const auto found = TranslationIndex().find(text);
  if (found != TranslationIndex().end()) return std::string(Localized(*found->second, language));
  return TranslateDynamic(text, language);
}

}  // namespace trg::hub
