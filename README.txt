IRON MAN — PWA files for GitHub Pages

Upload these files/folders to the ROOT of your repository's main branch:
- index.html (replace the old one)
- manifest.webmanifest
- sw.js
- icons/ (the whole folder)

Keep the filenames and folder names exactly as shown.
Then wait for GitHub Pages to redeploy and open:
https://alexeysloyan2011-boop.github.io/game/

To build Android:
1. Open https://www.pwabuilder.com/
2. Enter https://alexeysloyan2011-boop.github.io/game/
3. Wait for the PWA check.
4. Choose Package for Stores -> Android -> Generate Package.
5. For a test APK choose the Android package option and download the generated ZIP.
6. Extract the ZIP and install the APK on your Android phone.

Important:
- This package prepares the website as an installable PWA; it does not itself contain a built APK.
- Save any signing key/keystore and its passwords safely if you create a signed app.
- A Trusted Web Activity may need assetlinks.json for a fully verified, address-bar-free app.
