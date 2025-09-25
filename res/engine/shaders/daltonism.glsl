uniform sampler2D texture; // Texture d'entrée
uniform int mode;          // Mode de daltonisme (1 = Protanopia, 2 = Deuteranopia, 3 = Tritanopia, 4 = Achromatopsia)

void main() {
    vec4 color = texture2D(texture, gl_TexCoord[0].xy); // get la couleur du pixel
    vec3 filteredColor;

    if (mode == 1) {
        // Protanopia
        filteredColor.r = 0.566 * color.g + 0.433 * color.b;
        filteredColor.g = 0.558 * color.r + 0.442 * color.b;
        filteredColor.b = color.b;
    } else if (mode == 2) {
        // Deuteranopia
        filteredColor.r = 0.625 * color.r + 0.375 * color.b;
        filteredColor.g = 0.7 * color.r + 0.3 * color.b;
        filteredColor.b = color.b;
    } else if (mode == 3) {
        // Tritanopia
        filteredColor.r = color.r;
        filteredColor.g = 0.95 * color.r + 0.05 * color.g;
        filteredColor.b = 0.05 * color.r + 0.95 * color.g;
    } else if (mode == 4) {
        // Achromatopsia
        float gray = 0.299 * color.r + 0.587 * color.g + 0.114 * color.b;
        filteredColor = vec3(gray, gray, gray);
    } else {
        // Default (Pas de filtre)
        filteredColor = color.rgb;
    }

    gl_FragColor = vec4(filteredColor, color.a); // apply la nouvelle couleur
}
