<!DOCTYPE html>
<html lang="en">
  <head>
    <meta name="author" content="Regy Special">
    <meta name="description" content="project organization">
    <meta name="keyword" content="regy-special-project">
    <meta charset="UTF-8">
    <meta name="application-name" content="github/regy-special-project/organization/projectStructure/php/README.php">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <link rel="stylesheet" type="text/css" href="../css/style.css">
    <script defer src="../javascript/script.js"></script>
    <title>projectStructure</title>
  </head>
  <body>
    <form method="get">
      <select name="view">
        <option value="tree">tree</option>
        <option value="square">square</option>
      </select>
      <button name="inputSend" value="1">output</button>
    </form>
    <h1>regy-special-project</h1>
    <pre>coso</pre>
    <?php
      function searchDir(string $path)
      {
        $entry = scandir($path);
        for ($i = 2;$i < count($entry);$i++)
          {
          $fileOrDir = str_replace('<', '&lt;', str_replace('>', '&gt;', str_replace('"', "&doublequote;", $entry[$i])));
          $fileType = filetype("$path/$fileOrDir");
          $fileMime = mime_content_type("$path/$fileOrDir");
          switch ($_GET['view'])
          {
            case 'square':
              echo "<div id=\"ID\" class=\"$fileType:$fileMime\">$fileOrDir";
              if (is_dir("$path/$fileOrDir"))
                searchDir("$path/$fileOrDir");
              echo "</div>\n";
              break;
            case 'tree':
              $full="$path/$fileOrDir";
              $branch=str_replace("$path/",str_repeat("-",strlen("$path/")),$full);
              echo "<p>$branch</p>\n";
              if (is_dir("$path/$fileOrDir"))
                searchDir("$path/$fileOrDir");
              break;
          }
        }
      }
      searchDir("../..");
    ?>
  </body>
</html>