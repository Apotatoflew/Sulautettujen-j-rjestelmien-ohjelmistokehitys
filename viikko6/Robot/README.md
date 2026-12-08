# Viikko 6: Robot Framework

1. Flashaa `viikko6`-ohjelma laitteelle.
2. Vaihda `week6.robot`-tiedoston `${com}` omaksi COM-portiksi (tai anna komentorivillä `--variable com:COM3`).
3. `pip install robotframework robotframework-seriallibrary`
4. `robot week6.robot`

Robotti lähettää aikamerkkijonon ja rivinvaihdon, ja laite vastaa pelkällä luvulla:
sekunnit (esim `000120` -> `80`) tai virhekoodi (esim `001067` -> `-3`).
