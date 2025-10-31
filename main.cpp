#include <iostream>
#include <fstream>
#include <string>

using namespace std;
int main()
{
    cout << "Ahoj, jdeme vygenerovat HTML" << endl;

    ofstream fout("/Users/jakubpluhacek/CLionProjects/SablonaHTML/index.html");
    fout << "<!DOCTYPE html>\n";
    fout << "<html>\n";
    fout << "<head>\n";
    fout << "<title>Generovani HTML struktury</title>\n";
    cout << "Chces pridat stylovani tabulky? (a/n): ";
    char choosing;
    cin >> choosing;
    if(choosing != 'a') {
        cin.ignore();
    }else {
        fout << "<link rel=" "stylesheet" " href=" "styles.css" ">\n";
        ofstream foutStyles("/Users/jakubpluhacek/CLionProjects/SablonaHTML/styles.css");
        foutStyles << "* { \n"
                "  box-sizing: border-box; \n"
                "} \n"
                "\n"
                "body { \n"
                "  --bg-color: #2E3D49; \n"
                "  margin: 0; \n"
                "  padding: 0; \n"
                "  font-family: sans-serif; \n"
                "  background-color: var(--bg-color); \n"
                "} \n"
                "\n"
                "main { \n"
                "  display: flex; \n"
                "  justify-content: center; \n"
                "  align-items: center; \n"
                "  width: 100vw; \n"
                "  height: 100vh; \n"
                "  padding: 1.5vmax; \n"
                "} \n"
                "\n"
                "table { \n"
                "  --accent-color: #fff; \n"
                "  --text-color: #02B3E4; \n"
                "  --border-color: #0E8FB5; \n"
                "  width: 100vw; \n"
                "  height: 100%; \n"
                "  text-align: center; \n"
                "  color: var(--text-color); \n"
                "  border-collapse: separate; \n"
                "  border-spacing: 0; \n"
                "} \n"
                "\n"
                "td { \n"
                "  width: 10%; \n"
                "  height: 10%; \n"
                "  transform-origin: center; \n"
                "  transition: none; \n"
                "} \n"
                "\n"
                "td + td { \n"
                "  border-left: 1px solid var(--border-color); \n"
                "} \n"
                "\n"
                "tr + tr td { \n"
                "  border-top: 1px solid var(--border-color); \n"
                "} \n"
                "\n"
                "td:hover, \n"
                "tr:hover td:first-child, \n"
                ".row-1 .on-hover { \n"
                "  color: var(--accent-color); \n"
                "  background-color: var(--bg-color); \n"
                "  border: 1px solid var(--accent-color); \n"
                "  border-radius: 5px; \n"
                "} \n"
                "\n"
                "td:hover { \n"
                "  transform: scale(1.1); \n"
                "  transition: all .05s; \n"
                "} \n"
                "\n"
                "tr:hover td:first-child, \n"
                ".row-1 .on-hover { \n"
                "  transform: scale(1.2); \n"
                "  transition: all .1s; \n"
                "} \n"
                "\n"
                ".row-1 td, \n"
                ".col-1 { \n"
                "  font-weight: bold; \n"
                "  color: var(--accent-color); \n"
                "} \n"
                "\n"
                "@media (min-width: 860px) and (max-width: 1279px) { \n"
                "  table { \n"
                "    font-size: 20px; \n"
                "  } \n"
                "} \n"
                "\n"
                "@media (min-width: 1280px) and (max-width: 1919px) { \n"
                "  table { \n"
                "    width: 70vw; \n"
                "    font-size: 24px; \n"
                "  } \n"
                "} \n"
                "\n"
                "@media (min-width: 1920px) { \n"
                "  table { \n"
                "    width: 50vw; \n"
                "    font-size: 28px; \n"
                "  } \n"
                "} \n";
        foutStyles.close();
        ofstream foutScript("/Users/jakubpluhacek/CLionProjects/SablonaHTML/script.js");
        // write script tag with defer to index.html so browser loads it after parsing
        fout << "<script src=\"script.js\" defer></script>\n";
        // write JS wrapped in DOMContentLoaded to be extra safe
        foutScript << "document.addEventListener('DOMContentLoaded', () => {\n"
                   "  const table = document.querySelector('table');\n"
                   "  const allCells = [...document.querySelectorAll('td')];\n"
                   "  const mainCells = [...document.querySelectorAll('.row-1 td')];\n"
                   "\n"
                   "  function handleMouseover(cell) {\n"
                   "    cell.addEventListener('mouseover', () => {\n"
                   "      mainCells.some(mainCell => {\n"
                   "        mainCell.classList.remove('on-hover');\n"
                   "        mainCell.classList.contains(cell.classList) && mainCell.classList.add('on-hover');\n"
                   "      });\n"
                   "    });\n"
                   "  }\n"
                   "\n"
                   "  allCells.forEach(handleMouseover);\n"
                   "\n"
                   "  if (table) {\n"
                   "    table.addEventListener('mouseleave', () => mainCells.forEach(mainCell => mainCell.classList.remove('on-hover')));\n"
                   "  }\n"
                   "});\n";
        foutScript.close();
    }
    fout << "</head>\n";
    fout << "<body>\n";
    fout << "<h1>HTML templater</h1>\n";
    fout << "<table>\n";
    int rows, cols;
    cout << "Zadejte pocet radku tabulky: ";
    cin >> rows;
    cout << "Zadejte pocet sloupcu tabulky: ";
    cin >> cols;
    cin.ignore();
    for (int i = 0; i < rows; i++) {
        if(i == 0) {
            fout << "<tr class=""row-1"">\n";
        }else fout << "<tr>\n";
        for (int j = 0; j < cols; j++) {
            string content;
            cout << "Zadejte obsah pro bunku (" << i + 1 << ", " << j + 1 << "): ";
            getline(cin, content);
            fout << "<td class=""col-" << j + 1 << ">" << content << "</td>\n";
        }
        fout << "</tr>\n";
    }
    fout << "</table>\n";
    fout << "</body>\n";
    fout << "</html>\n";
    fout.close();
    return 0;
}