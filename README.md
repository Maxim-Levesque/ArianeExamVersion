# Ariane - Station DHT22 connectee

Projet Ariane complet, construit en partant de l'iteration 6 du cours
et en continuant les iterations en ordre jusqu'a la mise en service.

## Ce que fait le systeme

- Lit la temperature et l'humidite d'un DHT22 en alternance, toutes
  les 2 secondes (broche 27).
- Valide chaque observation : temperature entre -40 et 80, humidite
  entre 0 et 100, NaN rejete.
- Determine l'etat du systeme selon l'humidite : ACTIF sous 60 %,
  ALERTE de 60 a 74 %, CRITIQUE a 75 % et plus, ERREUR si la donnee
  est invalide.
- Affiche localement sur OLED et sur le port serie, DEL d'etat sur
  la broche 2.
- Publie chaque observation en JSON sur MQTT :
  `ariane/cgrdl/station01/observations`
  Exemple : {"source":"dht22_temperature","type":"temperature","value":23.5,"unit":"°C","timestamp":123456,"state":"ACTIF"}
- Recoit la commande buzzer sur `ariane/cgrdl/station01/commands` :
  {"command":"buzzer","duration":1000}
  Duree optionnelle, defaut 1000 ms, entier positif, maximum 5000 ms.
  Buzzer sur GPIO 17, 2000 Hz, non bloquant.
- Publie un ACK apres chaque commande sur
  `ariane/cgrdl/station01/acks` :
  {"command":"buzzer","success":true,"message":"Buzzer active","timestamp":123456}
  En cas d'erreur, success vaut false avec un message explicite.
- Reconnexions Wi-Fi et MQTT non bloquantes toutes les 5 secondes.
  Aucun delay() dans la boucle.

## Cote serveur

- Node-RED : reception MQTT, validation, routage par type
  (temperature, humidity, autre), transformation et ecriture dans
  InfluxDB, mesure ariane_observation, tags source, type, state, unit,
  champ value. Endpoint HTTP pour envoyer la commande buzzer.
  Ecoute des ACK et ecriture dans la mesure ariane_ack.
- InfluxDB : bucket ariane_examen pour la preparation.
- Grafana : panneaux Temperature (serie temporelle, °C), Humidite
  (serie temporelle, %), Etat du systeme (dernier etat), ACKs et
  formulaire d'envoi de la commande buzzer.

## Avant de compiler

Dans `include/config/Config.h`, remplir :

- WIFI_SSID et WIFI_PASSWORD (reseau 2,4 GHz)
- MQTT_PASSWORD (mot de passe de l'utilisateur MQTT ariane)

Le broker vise est 187.6.168.43 port 1883. Le port 1883 doit etre
ouvert en sortie sur le reseau utilise.

## Compilation et transfert

```bash
pio run
pio run -t upload
pio device monitor
```

## Mise en service (iteration 13)

Demarrer dans l'ordre : broker MQTT, InfluxDB, Node-RED (deployer le
flux), Grafana, puis l'ESP32. Verifier chaque maillon : publications
sur le topic des observations, debug Node-RED, donnees dans InfluxDB,
panneaux Grafana a jour, envoi de la commande buzzer et reception de
l'ACK.

## Tests de robustesse (iteration 11)

- Perte du Wi-Fi puis retour : reconnexion automatique.
- Arret et redemarrage du broker : reconnexion et reabonnement.
- JSON invalide sur commands : ACK success false, aucune activation.
- Commande inconnue : ACK success false.
- Duree excessive, par exemple 10000 : refusee, ACK success false.
- Duree absente : defaut 1000 ms.
- Capteur debranche ou lecture NaN : observation rejetee, etat ERREUR.
- Redemarrage de l'ESP32 : reprise des publications et de l'abonnement.
- Valeurs limites d'humidite : 59 ACTIF, 60 ALERTE, 74 ALERTE,
  75 CRITIQUE, retour a 40 ACTIF.
