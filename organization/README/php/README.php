<!doctype html>

<!--php reimplementation of "README.md" github repository file-->
<html>
  <head>
    <title>github/Regy Special/regy-special-project/README.php</title>
    <meta name="author" content="Regy Special">
    <meta name="description" content="php reimplementation of \"README.md\" github repository file">
    <meta name="keyword" content="regy-special-project">
    <meta charset="UTF-8">
    <meta name="application-name" content="github/Regy special/regy-special-project/README.php">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <link rel="stylesheet" type="text/css" href="../css/style.css">
    <script defer src="../javascript/script.js"></script>
  </head>
  <body>
    <form method="GET" id="formBar">
      <input type="search" placeholder="inserire qui una stringa" name="HTMLFilter" id="HTMLFilter">
      <input type="search" placeholder="inserire una lingua" name="languageFilter" id="languageFilter">
    </form>
    <h1>Regy Special Project</h1>
    <hr>
    <h2>Autore: Regy Special</h2>
    <h2>Data di creazione del progetto: lunedì 18 novembre 2024 14:25</h2>
    <hr>
    <h2>Prefazione:</h2>
    <hr>
    <p>Il seguente progetto ha lo scopo di sviluppare un videogioco performante indipendente da Toolkit grafici, audio, eccetera (salvo eccezioni per cui l'assenza di toolkit rende difficile la creazione, la progettazione, lo sviluppo e/o la manutenzione del software) o librerie non standard (salvo eccezioni per cui l'assenza di toolkit rende difficile la creazione, la progettazione, lo sviluppo e/o la manutenzione del software e/o l'uso delle librerie standard non è necessario) e non dipendenti dal sistema oprativo.</p>
    <hr>

    <p>Requisiti fissati:</p>
    <br>
    <ol>
      <li>Sistemi Operativi: Multipiattaforma</li>
      <li>CPU: Multipiattaforma</li>
    </ol>
    <br>
    <p>Risultati attuali:</p>
    <ol>
      <li>Sistemi Operativi: Windows,Linux,MacOS</li>
      <li>CPU: x86_64,AMD</li>
    </ol>

    <table>
      <caption>Progettazione del videogioco per sistema operativo</caption>
      <tr>
        <th>Linguaggi di programmazione</th>
        <th>Sistemi operativi</th>
        <th>Librerie</th>
      </tr>
      <tr>
        <td>C/C++</td>
        <td>Windows e cloni (React OS, GreenTeaOS)</td>
        <td>WinAPI</td>
      </tr>
      <tr>
        <td>C/C++/Go</td>
        <td>Unix e cloni (Linux, FreeBSD, NetBSD, OpenBSD...)</td>
        <td>Xorg or Wayland Graphic Server</td>
      </tr>
      <tr>
        <td>C/Swift</td>
        <td>MacOS e cloni (iOS, tvOS...)</td>
        <td>Unix system calls, AppKit, UIKit, AVKit and other Apple Frameworks</td>
      </tr>
    </table>

    <h1>Prorammi usati</h1>
    <ol>
      <li>yt-dlp</li>
      <li>MinGW</li>
      <li>Make</li>
      <li>GNU C Compiler (gcc)</li>
      <li>GNU C++ Compiler (g++)</li>
      <li>Google Official Go Compiler (go)</li>
      <li>Apple Official Swift Compiler (swiftc)</li>
    </ol>

    <table>
      <caption>Programmi usati</caption>
      <tr>
        <td>yt-dlp</td>
      </tr>
      <tr>
        <td>GNU C Compiler</td>
      </tr>
      <tr>
        <td>GNU C++ Compiler</td>
      </tr>
      <tr>
        <td>Google Official Go Compiler</td>
      </tr>
      <tr>
        <td>Apple Official Swift Compiler</td>
      </tr>
    </table>

    <div>
      <h2>Impieghi dei linguaggi di programmazione</h2>
    </div>

    <table>
      <caption>Impieghi dei linguaggi di programmazione:</caption>
      <tr>
        <th>Linguaggi di programmazione</th>
        <th>Sistema operativo</th>
        <th>Impiego</th>
      </tr>
      <tr>
        <td>C</td>
        <td>Windows e cloni (React OS, GreenTeaOS)</td>
        <td>WinAPI</td>
        <td>X Server</td>
      </tr>
      <tr>
        <td>C++</td>
        <td>Unix e cloni (Linux, FreeBSD, NetBSD, OpenBSD...)</td>
      </tr>
      <tr>
        <td>Go</td>
        <td>Xorg or Wayland Graphic Server</td>
      </tr>
      <tr>
        <td>Swift</td>
        <td>MacOS e cloni (iOS, tvOS...)</td>
        <td>Unix system calls, AppKit, UIKit, AVKit and other Apple Frameworks
      </tr>
    </table>

    <table>
      <caption>Struttura classi:</caption>
      <tr>
        <td>ordine accessori</td>
        <td>
          <ol>
            <li>privato</li>
            <li>protetto</li>
            <li>pubblico</li>
          </ol>
        </td>
      </tr>
      <tr>
        <td>ordine dati</td>
        <td>
          <ol>
            <li>proprietà</li>
            <li>metodi</li>
          </ol>
        </td>
      </tr>
      <tr>
        <td>ordine proprietà</td>
        <td>
          <ol>
            <li>statiche</li>
            <li>dinamiche</li>
          </ol>
        </td>
      </tr>
      <tr>
        <td>ordine metodi</td>
        <td>
          <ol>
            <li>statici</li>
            <li>dinamici</li>
          </ol>
        </td>
      </tr>
      <tr>
        <td>ordine funzione metodi</td>
        <td>
          <ol>
            <li>costruttore</li>
            <li>distruttore</li>
            <li>ricevitori (getters)</li>
            <li>modificatori (setters)</li>
            <li>altro</li>
          </ol>
        </td>
      </tr>
      <tr>
        <td>ordine virtualità metodi</td>
        <td>
          <ol>
            <li>virtuali</li>
            <li>non virtuali</li>
          </ol>
        </td>
      </tr>
    </table>
    
    <svg id="programmingLanguagesUse" width="500" height="500">
      <circle cx="250" cy="250" r="50" style="fill:blue;"/>
      <text x="217" y="280" style="fill:red;stroke=blue;font-size:100px;">C</text>
      <circle cx="500" cy="500" r="50" style="fill:blue;"/>
      <text x="500" y="500" style="fill:red;stroke=blue;font-size:100px;">Swift</text>
    </svg>

    <iframe src="../../projectStructure/php/projectStructure.php" width="100%"></iframe>
  </body>
</html>