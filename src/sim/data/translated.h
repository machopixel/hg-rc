/* The game's translated texts: each points at its text in the language file, set at start-up by the text set-up
   (menu/text_init.c: Lang_Find of the text's key) and used by the menus, the HUD, the radio and the messages. In the
   order 1.2 kept them. */
#ifndef HG_SIM_DATA_TRANSLATED_H
#define HG_SIM_DATA_TRANSLATED_H

typedef struct TranslatedTexts {
    const char *targeting;  /* "Targeting " (was 0x101c4558) */
    const char *sirIDonTSee2;  /* "Sir, I don't see any" (was 0x101c455c) */
    const char *warningPowerLoss;  /* "WARNING POWER LOSS" (was 0x101c4560) */
    const char *hatRight;  /* "Hat Right" (was 0x101c4564) */
    const char *iHaveNoCover;  /* "I have no cover" (was 0x101c4568) */
    const char *currentForm;  /* "Current Form:" (was 0x101c456c) */
    const char *idle;  /* "Idle " (was 0x101c4570) */
    const char *throttleControl;  /* "Throttle Control" (was 0x101c4574) */
    const char *fleeToWindows2;  /* "FLEE TO WINDOWS" (was 0x101c4578) */
    const char *systemsStatus;  /* "SYSTEMS STATUS" (was 0x101c457c) */
    const char *displayDetail;  /* "Display detail" (was 0x101c4580) */
    const char *guarding;  /* "Guarding" (was 0x101c4584) */
    const char *letMeLook;  /* "Let me look" (was 0x101c4588) */
    const char *bravo;  /* "Bravo" (was 0x101c458c) */
    const char *theyGotMe;  /* "They got me!" (was 0x101c4590) */
    const char *fallingIn2;  /* "Falling in" (was 0x101c4594) */
    const char *whatTarget;  /* "What target\077" (was 0x101c4598) */
    const char *downUp2;  /* "Down/Up" (was 0x101c459c) */
    const char *leftRight2;  /* "Left/Right" (was 0x101c45a0) */
    const char *gifSavedHg0000Gif;  /* "GIF saved - HG0000\077.GIF" (was 0x101c45a4) */
    const char *timeCompressionDisabled;  /* "Time compression disabled" (was 0x101c45a8) */
    const char *timeCompressionEnabled;  /* "Time compression enabled" (was 0x101c45ac) */
    const char *automaticEjectionOn;  /* "Automatic ejection ON" (was 0x101c45b0) */
    const char *automaticEjectionOff;  /* "Automatic ejection OFF" (was 0x101c45b4) */
    const char *iDonTSeeCover;  /* "I don't see cover" (was 0x101c45b8) */
    const char *savingHudConfiguration;  /* "Saving HUD configuration" (was 0x101c45bc) */
    const char *waitingForPlayersFunctionDeactivated;  /* "Waiting for players...Function deactivated." (was 0x101c45c0) */
    const char *pressSpacebarToAdvanceViewpoint;  /* "Press SPACEBAR to advance viewpoint, or CTRL" (was 0x101c45c4) */
    const char *exitingMissionArea;  /* "Exiting Mission Area..." (was 0x101c45c8) */
    const char *leftRight;  /* "Left/Right" (was 0x101c45cc) */
    const char *tracker;  /* "Tracker" (was 0x101c45d0) */
    const char *button;  /* "Button" (was 0x101c45d4) */
    const char *tracker2;  /* "tracker" (was 0x101c45d8) */
    const char *joystick2;  /* "joystick" (was 0x101c45dc) */
    const char *joystick;  /* "Joystick" (was 0x101c45e0) */
    const char *music;  /* "Music" (was 0x101c45e4) */
    const char *engaging;  /* "Engaging " (was 0x101c45e8) */
    const char *terrainTextmaps;  /* "Terrain textmaps" (was 0x101c45ec) */
    const char *lineAbreast;  /* "Line Abreast" (was 0x101c45f0) */
    const char *m;  /* "m" (was 0x101c45f4) */
    const char *autopilot3;  /* "Autopilot" (was 0x101c45f8) */
    const char *inspectionSuccessful2;  /* "Inspection successful" (was 0x101c45fc) */
    const char *infrared2;  /* "infrared" (was 0x101c4600) */
    const char *lowLight2;  /* "low light" (was 0x101c4604) */
    const char *arm2;  /* "arm" (was 0x101c4608) */
    const char *engine2;  /* "engine" (was 0x101c460c) */
    const char *noCoverSir;  /* "No cover, Sir" (was 0x101c4610) */
    const char *engineDamageCritical2;  /* "engine damage critical" (was 0x101c4614) */
    const char *sensors2;  /* "sensors" (was 0x101c4618) */
    const char *camera2;  /* "camera" (was 0x101c461c) */
    const char *statisticOnLine;  /* "Statistic on-line" (was 0x101c4620) */
    const char *sir;  /* "Sir" (was 0x101c4624) */
    const char *gotHim;  /* "Got him" (was 0x101c4628) */
    const char *guardingSir;  /* "Guarding Sir" (was 0x101c462c) */
    const char *movingOut;  /* "Moving out" (was 0x101c4630) */
    const char *killedOneSir;  /* "Killed one Sir." (was 0x101c4634) */
    const char *schrtMedicalTeamSchrt;  /* "<schrt> medical team <schrt>" (was 0x101c4638) */
    const char *rogerReturning;  /* "Roger, returning" (was 0x101c463c) */
    const char *explosionChunks;  /* "Explosion chunks" (was 0x101c4640) */
    const char *thereIsNothingThere;  /* "There is nothing there" (was 0x101c4644) */
    const char *mascMalfunction;  /* "MASC malfunction." (was 0x101c4648) */
    const char *poweringUp;  /* "Powering up..." (was 0x101c464c) */
    const char *commandSquad;  /* "Command Squad" (was 0x101c4650) */
    const char *luckyHere;  /* "Lucky here." (was 0x101c4654) */
    const char *standingBy;  /* "Standing by." (was 0x101c4658) */
    const char *closingOnContact;  /* "closing on contact" (was 0x101c465c) */
    const char *requestAirStrike;  /* "Request Air-Strike" (was 0x101c4660) */
    const char *roger;  /* "Roger" (was 0x101c4664) */
    const char *startingMySweep;  /* "Starting my sweep" (was 0x101c4668) */
    const char *chucke;  /* "<chucke>" (was 0x101c466c) */
    const char *commandPoint42;  /* "COMMAND POINT 4" (was 0x101c4670) */
    const char *damageCriticalShcrt;  /* "Damage critical <shcrt>" (was 0x101c4674) */
    const char *rogerFallingBack2;  /* "Roger, falling back" (was 0x101c4678) */
    const char *iHaveNoTarget;  /* "I have no target" (was 0x101c467c) */
    const char *escToExit;  /* "(Esc to exit)" (was 0x101c4680) */
    const char *missionTimeExceeded;  /* "Mission time exceeded" (was 0x101c4684) */
    const char *missionFailed;  /* "Mission failed" (was 0x101c4688) */
    const char *failed;  /* "failed" (was 0x101c468c) */
    const char *nothingToHideBehind;  /* "Nothing to hide behind" (was 0x101c4690) */
    const char *iSeeNoCover;  /* "I see no cover" (was 0x101c4694) */
    const char *perspective;  /* "Perspective" (was 0x101c4698) */
    const char *successful;  /* "successful" (was 0x101c469c) */
    const char *warlockResponding;  /* "Warlock responding" (was 0x101c46a0) */
    const char *ready;  /* "Ready" (was 0x101c46a4) */
    const char *rogerIMOnHim;  /* "Roger, I'm on him" (was 0x101c46a8) */
    const char *rogerFallingBack;  /* "Roger, falling back" (was 0x101c46ac) */
    const char *hatup;  /* "HatUp" (was 0x101c46b0) */
    const char *yesSirMovingOut;  /* "Yes Sir, moving out." (was 0x101c46b4) */
    const char *yesSirIAmWith;  /* "Yes Sir, I am with you." (was 0x101c46b8) */
    const char *yesSir2;  /* "Yes sir" (was 0x101c46bc) */
    const char *yesSirIAmWith2;  /* "Yes Sir, I am with you." (was 0x101c46c0) */
    const char *sirIDonTSee;  /* "Sir, I don't see any" (was 0x101c46c4) */
    const char *henryReporting;  /* "Henry reporting" (was 0x101c46c8) */
    const char *henryReporting2;  /* "Henry reporting" (was 0x101c46cc) */
    const char *rogerEngaging;  /* "Roger, engaging" (was 0x101c46d0) */
    const char *thereIsNoneSir2;  /* "There is none, sir" (was 0x101c46d4) */
    const char *yesSir;  /* "Yes Sir" (was 0x101c46d8) */
    const char *iVeGotEm2;  /* "I've got'em." (was 0x101c46dc) */
    const char *formingUpSir;  /* "Forming up Sir" (was 0x101c46e0) */
    const char *fleeToWindows;  /* "Flee to Windows" (was 0x101c46e4) */
    const char *formingUpSir2;  /* "Forming up Sir." (was 0x101c46e8) */
    const char *thereIsNoneSir;  /* "There is none, sir" (was 0x101c46ec) */
    const char *missionSuccessful;  /* "Mission successful" (was 0x101c46f0) */
    const char *hectorAtYourSide;  /* "Hector at your side" (was 0x101c46f4) */
    const char *readyForBattle;  /* "Ready for battle" (was 0x101c46f8) */
    const char *engaging2;  /* "Engaging" (was 0x101c46fc) */
    const char *itSCovered2;  /* "It's covered" (was 0x101c4700) */
    const char *willDo;  /* "Will do" (was 0x101c4704) */
    const char *cannotAquireAudioCdDevice;  /* "Cannot aquire audio CD device. Please close " (was 0x101c4708) */
    const char *scratchOne;  /* "Scratch one" (was 0x101c470c) */
    const char *heavyGearMessage;  /* "Heavy Gear Message" (was 0x101c4710) */
    const char *scream2;  /* "<scream>" (was 0x101c4714) */
    const char *returning;  /* "Returning" (was 0x101c4718) */
    const char *youHaveNoTarget;  /* "You have no target" (was 0x101c471c) */
    const char *reconning;  /* "Reconning " (was 0x101c4720) */
    const char *low;  /* "Low" (was 0x101c4724) */
    const char *spikeHere;  /* "Spike here" (was 0x101c4728) */
    const char *attack;  /* "Attack" (was 0x101c472c) */
    const char *onLine;  /* "On-line" (was 0x101c4730) */
    const char *engagingTarget;  /* "Engaging target" (was 0x101c4734) */
    const char *gotItCovered;  /* "Got it covered" (was 0x101c4738) */
    const char *rogerBeginningReconoiter;  /* "Roger, beginning reconoiter" (was 0x101c473c) */
    const char *enemyDown;  /* "Enemy down" (was 0x101c4740) */
    const char *scrshtIMTrappedScrsht;  /* "<scrsht> I'm trapped <scrsht>" (was 0x101c4744) */
    const char *returningToFormation;  /* "Returning to formation" (was 0x101c4748) */
    const char *noTargetThereSir;  /* "No target there sir" (was 0x101c474c) */
    const char *particles;  /* "Particles" (was 0x101c4750) */
    const char *noCoverSir2;  /* "No cover, Sir" (was 0x101c4754) */
    const char *text3dsound;  /* "3Dsound" (was 0x101c4758) */
    const char *lynxOnLine;  /* "Lynx on-line" (was 0x101c475c) */
    const char *ready2;  /* "Ready" (was 0x101c4760) */
    const char *rogerHeSMine;  /* "Roger, he's mine" (was 0x101c4764) */
    const char *targetCovered;  /* "Target covered" (was 0x101c4768) */
    const char *scoutingSir;  /* "Scouting sir" (was 0x101c476c) */
    const char *targetDestroyed;  /* "Target destroyed" (was 0x101c4770) */
    const char *scream;  /* "<scream>" (was 0x101c4774) */
    const char *returningSir;  /* "Returning sir" (was 0x101c4778) */
    const char *shriekWhere;  /* "<shriek> Where\077" (was 0x101c477c) */
    const char *flankMyTarget;  /* "Flank my target" (was 0x101c4780) */
    const char *disengage;  /* "Disengage" (was 0x101c4784) */
    const char *eagleResponding;  /* "Eagle responding" (was 0x101c4788) */
    const char *standingBy2;  /* "Standing by" (was 0x101c478c) */
    const char *attackMyTarget;  /* "Attack My Target" (was 0x101c4790) */
    const char *high;  /* "High" (was 0x101c4794) */
    const char *rogerClosing;  /* "Roger, closing" (was 0x101c4798) */
    const char *rogerBeginningMySweep;  /* "Roger, beginning my sweep" (was 0x101c479c) */
    const char *enemyZeroed;  /* "Enemy zeroed" (was 0x101c47a0) */
    const char *damageCriticalSchrt;  /* "Damage Critical <schrt>" (was 0x101c47a4) */
    const char *fallingIn;  /* "Falling in" (was 0x101c47a8) */
    const char *youHaveNoTargetSir;  /* "You have no target Sir" (was 0x101c47ac) */
    const char *combatVariables2;  /* "COMBAT VARIABLES" (was 0x101c47b0) */
    const char *wayPoint;  /* "Way Point" (was 0x101c47b4) */
    const char *unknown;  /* "Unknown" (was 0x101c47b8) */
    const char *audioVolume;  /* "AUDIO VOLUME" (was 0x101c47bc) */
    const char *contentsUnknown;  /* "Contents unknown" (was 0x101c47c0) */
    const char *outOfRange;  /* "out of range" (was 0x101c47c4) */
    const char *imageEmhancement;  /* "Image Emhancement" (was 0x101c47c8) */
    const char *locking;  /* "Locking" (was 0x101c47cc) */
    const char *locked;  /* "Locked" (was 0x101c47d0) */
    const char *gear;  /* "Gear" (was 0x101c47d4) */
    const char *installation;  /* "Installation" (was 0x101c47d8) */
    const char *leftbtn;  /* "LeftBtn" (was 0x101c47dc) */
    const char *middlebtn;  /* "MiddleBtn" (was 0x101c47e0) */
    const char *noData;  /* "no data" (was 0x101c47e4) */
    const char *rightbtn;  /* "RightBtn" (was 0x101c47e8) */
    const char *abortMission2;  /* "ABORT MISSION" (was 0x101c47ec) */
    const char *outOfRegenerationsPressSpacebar;  /* "Out of regenerations: Press SPACEBAR to adva" (was 0x101c47f0) */
    const char *engine;  /* "engine" (was 0x101c47f4) */
    const char *engineDamageCritical;  /* "engine damage critical" (was 0x101c47f8) */
    const char *sensors;  /* "sensors" (was 0x101c47fc) */
    const char *camera;  /* "camera" (was 0x101c4800) */
    const char *squadMate5Channel;  /* "SQUAD MATE 5 CHANNEL" (was 0x101c4804) */
    const char *arm;  /* "arm" (was 0x101c4808) */
    const char *autopilot2;  /* "Autopilot" (was 0x101c480c) */
    const char *inspectionSuccessful;  /* "Inspection successful" (was 0x101c4810) */
    const char *infrared;  /* "infrared" (was 0x101c4814) */
    const char *lowLight;  /* "low light" (was 0x101c4818) */
    const char *text5thaxis;  /* "5thAxis" (was 0x101c481c) */
    const char *silent;  /* "Silent " (was 0x101c4820) */
    const char *splashDamageOff;  /* "Splash Damage OFF" (was 0x101c4824) */
    const char *collisionDamageOff;  /* "Collision Damage OFF" (was 0x101c4828) */
    const char *collisionDamageOn;  /* "Collision Damage ON" (was 0x101c482c) */
    const char *heatTrackingOff;  /* "Heat Tracking OFF" (was 0x101c4830) */
    const char *heatTrackingOn;  /* "Heat Tracking ON" (was 0x101c4834) */
    const char *lodQualityLow;  /* "LOD Quality LOW" (was 0x101c4838) */
    const char *lodQualityHigh;  /* "LOD Quality HIGH" (was 0x101c483c) */
    const char *textures;  /* "Textures" (was 0x101c4840) */
    const char *combatVariables;  /* "Combat Variables" (was 0x101c4844) */
    const char *avoiding;  /* "Avoiding " (was 0x101c4848) */
    const char *objectDensity;  /* "Object density" (was 0x101c484c) */
    const char *downUp;  /* "Down/Up" (was 0x101c4850) */
    const char *hud;  /* "HUD" (was 0x101c4854) */
    const char *soundEffects;  /* "Sound Effects" (was 0x101c4858) */
    const char *hatUp;  /* "Hat Up" (was 0x101c4960) */
    const char *destroyed2;  /* "Destroyed " (was 0x101c4964) */
    const char *confirmationRequested;  /* "Confirmation requested" (was 0x101c4968) */
    const char *defendMyTarget;  /* "Defend my target" (was 0x101c496c) */
    const char *headroll;  /* "HeadRoll" (was 0x101c4970) */
    const char *bettyMessage;  /* "Betty Message" (was 0x101c4974) */
    const char *timeRemaining;  /* "Time remaining: " (was 0x101c4978) */
    const char *abortMission;  /* "Abort Mission" (was 0x101c497c) */
    const char *inProgress;  /* "In progress" (was 0x101c4980) */
    const char *echelonRight;  /* "Echelon Right" (was 0x101c4984) */
    const char *secondary2;  /* "Secondary: " (was 0x101c4988) */
    const char *secondary;  /* "Secondary: " (was 0x101c498c) */
    const char *commandGear1;  /* "Command Gear 1" (was 0x101c4990) */
    const char *primary;  /* "Primary: " (was 0x101c4994) */
    const char *squadMate3Channel;  /* "SQUAD MATE 3 CHANNEL" (was 0x101c4998) */
    const char *incomplete;  /* "InComplete" (was 0x101c499c) */
    const char *complete;  /* "Complete" (was 0x101c49a0) */
    const char *secondary3;  /* "Secondary: " (was 0x101c49a4) */
    const char *returnText;  /* "Return: " (was 0x101c49a8) */
    const char *lightAmplification;  /* "Light Amplification" (was 0x101c49ac) */
    const char *audioCtrl;  /* "Audio Ctrl" (was 0x101c49b0) */
    const char *squadMate2Channel;  /* "SQUAD MATE 2 CHANNEL" (was 0x101c49b4) */
    const char *gameCtrl;  /* "Game Ctrl" (was 0x101c49b8) */
    const char *thereIsNoCover;  /* "There is no cover" (was 0x101c49bc) */
    const char *confirmYourCowardice;  /* "Confirm your cowardice" (was 0x101c49c0) */
    const char *defending;  /* "Defending " (was 0x101c49c4) */
    const char *yes;  /* "Yes" (was 0x101c49c8) */
    const char *mouse;  /* "mouse" (was 0x101c49cc) */
    const char *mouse2;  /* "Mouse" (was 0x101c49d0) */
    const char *medium;  /* "Medium" (was 0x101c49d4) */
    const char *hatDown;  /* "Hat Down" (was 0x101c49d8) */
    const char *mouseDownUpMovement;  /* "Mouse Down/Up Movement" (was 0x101c49dc) */
    const char *mouseLeftRightMovement;  /* "Mouse Left/Right Movement" (was 0x101c49e0) */
    const char *brightness;  /* "BRIGHTNESS" (was 0x101c49e4) */
    const char *autoEject;  /* "Auto Eject" (was 0x101c49e8) */
    const char *youHaveNoTarget2;  /* "You have no target" (was 0x101c49ec) */
    const char *destroyedBy;  /* "destroyed by" (was 0x101c49f0) */
    const char *iMThere;  /* "I'm there" (was 0x101c49f4) */
    const char *successful2;  /* "successful." (was 0x101c49f8) */
    const char *rudder;  /* "Rudder" (was 0x101c49fc) */
    const char *exitedTheGame;  /* "exited the game." (was 0x101c4a00) */
    const char *destroyed;  /* "destroyed. " (was 0x101c4a04) */
    const char *iLlTakeALook3;  /* "I'll take a look" (was 0x101c4a08) */
    const char *safeAndSound;  /* "Safe and sound" (was 0x101c4a0c) */
    const char *theyGotMe2;  /* "They got me!" (was 0x101c4a10) */
    const char *resurrected;  /* "resurrected." (was 0x101c4a14) */
    const char *seeYouInHades;  /* "See you in Hades" (was 0x101c4a18) */
    const char *shutdown2;  /* "Shutdown " (was 0x101c4a1c) */
    const char *devilReady;  /* "Devil ready" (was 0x101c4a20) */
    const char *leftRightMovement;  /* "Left/Right Movement" (was 0x101c4a24) */
    const char *iLlGiveEmHell;  /* "I'll give \221em hell" (was 0x101c4a28) */
    const char *letSGo;  /* "Let's go" (was 0x101c4a2c) */
    const char *mrp36;  /* "MRP36" (was 0x101c4a30) */
    const char *lrp8;  /* "LRP8" (was 0x101c4a34) */
    const char *hrp24;  /* "HRP24" (was 0x101c4b40) */
    const char *lrp16;  /* "LRP16" (was 0x101c4b44) */
    const char *scoutMyTarget;  /* "Scout my target" (was 0x101c4b48) */
    const char *lbzk;  /* "LBZK" (was 0x101c4b4c) */
    const char *hrp48;  /* "HRP48" (was 0x101c4b50) */
    const char *lrp24;  /* "LRP24" (was 0x101c4b54) */
    const char *mbzk;  /* "MBZK" (was 0x101c4b58) */
    const char *irp10;  /* "IRP10" (was 0x101c4b5c) */
    const char *lrp32;  /* "LRP32" (was 0x101c4b60) */
    const char *hgm;  /* "HGM" (was 0x101c4b64) */
    const char *apgl;  /* "APGL" (was 0x101c4b68) */
    const char *mrp9;  /* "MRP9" (was 0x101c4b6c) */
    const char *lgl;  /* "LGL" (was 0x101c4b70) */
    const char *mrp18;  /* "MRP18" (was 0x101c4b74) */
    const char *hgl;  /* "HGL" (was 0x101c4b78) */
    const char *r2;  /* "R: " (was 0x101c4b7c) */
    const char *apm;  /* "APM" (was 0x101c4b80) */
    const char *lgm;  /* "LGM" (was 0x101c4b84) */
    const char *inFormation;  /* "In Formation " (was 0x101c4b88) */
    const char *vForm;  /* "V Form" (was 0x101c4b8c) */
    const char *km;  /* "km" (was 0x101c4b90) */
    const char *areYouSure;  /* "Are you sure\077" (was 0x101c4b94) */
    const char *noSquadMate;  /* "NO SQUAD MATE" (was 0x101c4b98) */
    const char *monitorBrightness;  /* "Monitor Brightness" (was 0x101c4b9c) */
    const char *cannotDoThis;  /* "cannot do this" (was 0x101c4ba0) */
    const char *attackingYourTarget2;  /* "attacking your target" (was 0x101c4ba4) */
    const char *joiningFormation;  /* "joining formation" (was 0x101c4ba8) */
    const char *patrollingYourTarget;  /* "patrolling your target" (was 0x101c4bac) */
    const char *text6thaxis;  /* "6thAxis" (was 0x101c4bb0) */
    const char *changeFormation;  /* "Change Formation" (was 0x101c4bb4) */
    const char *pushOkToDisableThis2;  /* "Push OK to disable this control and continue" (was 0x101c4bb8) */
    const char *cockpitControls;  /* "Cockpit Controls.\n\n" (was 0x101c4bbc) */
    const char *isNotConnectedProperly;  /* "is not connected properly.\n\n" (was 0x101c4bc0) */
    const char *theInputDevice2;  /* "The input device" (was 0x101c4bc4) */
    const char *requestEvacuation;  /* "Request Evacuation" (was 0x101c4bc8) */
    const char *r;  /* "R: " (was 0x101c4bcc) */
    const char *isAvailablePushOkTo;  /* "is available.\nPush OK to ignore this error " (was 0x101c4bd0) */
    const char *anInputDeviceHasCaused;  /* "An input device has caused an undefined erro" (was 0x101c4bd4) */
    const char *hatright;  /* "HatRight" (was 0x101c4bd8) */
    const char *andCheckTheWindowsControl;  /* "and check the Windows Control Panel settings" (was 0x101c4bdc) */
    const char *heavyGearMessage2;  /* "Heavy Gear Message" (was 0x101c4be0) */
    const char *toEliminateTheProblemYou2;  /* "To eliminate the problem, you should check t" (was 0x101c4be4) */
    const char *pushOkToDisableThis3;  /* "Push OK to disable this device and continue," (was 0x101c4be8) */
    const char *yourCockpitControlsWithoutUsing;  /* "your Cockpit Controls without using" (was 0x101c4bec) */
    const char *outOfTimeAt;  /* "Out of time at " (was 0x101c4bf0) */
    const char *incompletedAt;  /* "Incompleted at " (was 0x101c4bf4) */
    const char *range2;  /* "Range: " (was 0x101c4bf8) */
    const char *ctrlESendToEnemy;  /* " CTRL-E Send to enemy gears" (was 0x101c4bfc) */
    const char *tracking;  /* "Tracking: " (was 0x101c4c00) */
    const char *escToAbort;  /* " [Esc] to abort" (was 0x101c4c04) */
    const char *pressSpacebarToRegenerateOr;  /* "Press SPACEBAR to regenerate, or CTRL-Q to e" (was 0x101c4c08) */
    const char *enterSendToAllEsc;  /* " [Enter] Send to all,     [Esc] to abort" (was 0x101c4c0c) */
    const char *waitingForRemotePlayers;  /* "         Waiting for remote players..." (was 0x101c4c10) */
    const char *communicationTo;  /* "Communication to " (was 0x101c4c14) */
    const char *communication;  /* "Communication " (was 0x101c4c18) */
    const char *alt;  /* "Alt:" (was 0x101c4c1c) */
    const char *enterToSendEscTo;  /* " [Enter] to send,     [ESC] to abort" (was 0x101c4c20) */
    const char *enterSendToAll;  /* " [Enter] Send to all" (was 0x101c4c24) */
    const char *jets;  /* "Jets" (was 0x101c4c28) */
    const char *kills;  /* "Kills: " (was 0x101c4c2c) */
    const char *ctrlFSendToFriendly;  /* " CTRL-F Send to friendly gears" (was 0x101c4c30) */
    const char *disengage2;  /* "Disengage" (was 0x101c4c34) */
    const char *elapsedTime;  /* "Elapsed Time: " (was 0x101c4c38) */
    const char *completedAt;  /* "Completed at " (was 0x101c4c3c) */
    const char *throttle;  /* "Throttle" (was 0x101c4c40) */
    const char *dead;  /* "(dead)" (was 0x101c4c44) */
    const char *autopilot;  /* "AUTOPILOT" (was 0x101c4c48) */
    const char *missionObjectives;  /* "MISSION OBJECTIVES" (was 0x101c4c4c) */
    const char *shutdown;  /* "Shutdown..." (was 0x101c4c50) */
    const char *masc;  /* "MASC" (was 0x101c4c54) */
    const char *overridden;  /* "Overridden" (was 0x101c4c58) */
    const char *autopilotNotInstalled;  /* "AUTOPILOT NOT INSTALLED" (was 0x101c4c5c) */
    const char *heat;  /* "Heat" (was 0x101c4c60) */
    const char *noPlaceToGo;  /* "No place to go" (was 0x101c4c64) */
    const char *wheelsOn;  /* "WHEELS ON" (was 0x101c4c68) */
    const char *kph;  /* "Kph" (was 0x101c4c6c) */
    const char *none;  /* "None " (was 0x101c4c70) */
    const char *x3;  /* "x" (was 0x101c4c74) */
    const char *reportsTaskCompleteRejoiningFormatio;  /* "reports task complete. Rejoining formation" (was 0x101c4c78) */
    const char *formationChangeTo;  /* "Formation change to" (was 0x101c4c7c) */
    const char *echelonLeft2;  /* "echelon left" (was 0x101c4c80) */
    const char *missionChannel;  /* "MISSION CHANNEL" (was 0x101c4c84) */
    const char *engaged;  /* "engaged" (was 0x101c4c88) */
    const char *echelonRight2;  /* "echelon right" (was 0x101c4c8c) */
    const char *damaged;  /* "damaged" (was 0x101c4c90) */
    const char *lineAbreast2;  /* "line abreast" (was 0x101c4c94) */
    const char *iMHit;  /* "I'm hit!" (was 0x101c4c98) */
    const char *destroyed4;  /* "destroyed" (was 0x101c4c9c) */
    const char *lineAstern2;  /* "line astern" (was 0x101c4ca0) */
    const char *thatSAKill2;  /* "That's a kill" (was 0x101c4ca4) */
    const char *disabled2;  /* "disabled" (was 0x101c4ca8) */
    const char *veeForm;  /* "vee form" (was 0x101c4cac) */
    const char *thereIsNoTarget2;  /* "There is no target" (was 0x101c4cb0) */
    const char *engaged2;  /* "engaged" (was 0x101c4cb4) */
    const char *wedge2;  /* "wedge" (was 0x101c4cb8) */
    const char *followingYourLead;  /* "Following your lead" (was 0x101c4cbc) */
    const char *whichMoleHoleDoYou;  /* "Which mole hole do you want me to crawl into" (was 0x101c4cc0) */
    const char *heSThrough;  /* "He's through" (was 0x101c4cc4) */
    const char *byYourCommand;  /* "By your command" (was 0x101c4cc8) */
    const char *iLlTakeALook;  /* "I'll take a look" (was 0x101c4ccc) */
    const char *itShallBeSafe;  /* "It shall be safe" (was 0x101c4cd0) */
    const char *sabreHere;  /* "Sabre here" (was 0x101c4cd4) */
    const char *reportsSystemShutdown;  /* "reports system shutdown" (was 0x101c4cd8) */
    const char *noTarget;  /* "No target" (was 0x101c4cdc) */
    const char *heSDust;  /* "He's dust" (was 0x101c4ce0) */
    const char *emptyKey;  /* (was 0x101c4ce4) */
    const char *scouting;  /* "Scouting" (was 0x101c4ce8) */
    const char *inFormation2;  /* "In formation" (was 0x101c4cec) */
    const char *iMStruck;  /* "I'm struck" (was 0x101c4cf0) */
    const char *readyToStrike;  /* "Ready to strike" (was 0x101c4cf4) */
    const char *viperReporting;  /* "Viper reporting" (was 0x101c4cf8) */
    const char *defend;  /* "Defend" (was 0x101c4cfc) */
    const char *itWillBeProtected;  /* "It will be protected" (was 0x101c4d00) */
    const char *striking;  /* "Striking" (was 0x101c4d04) */
    const char *noTargetSir;  /* "No target, Sir" (was 0x101c4d08) */
    const char *leg2;  /* "leg" (was 0x101c4d0c) */
    const char *gearDamageCritical2;  /* "gear damage critical" (was 0x101c4d10) */
    const char *fireDetected2;  /* "fire detected" (was 0x101c4d14) */
    const char *niceShot;  /* "Nice shot" (was 0x101c4d18) */
    const char *torso2;  /* "torso" (was 0x101c4d1c) */
    const char *rogerScouting;  /* "Roger, scouting" (was 0x101c4d20) */
    const char *bearing;  /* "Bearing: " (was 0x101c4d24) */
    const char *autoCannon2;  /* "auto cannon" (was 0x101c4d28) */
    const char *torsoLocked2;  /* "torso locked" (was 0x101c4d2c) */
    const char *iMWithYou;  /* "I'm with you" (was 0x101c4d30) */
    const char *laser2;  /* "laser" (was 0x101c4d34) */
    const char *head2;  /* "head" (was 0x101c4d38) */
    const char *heGotMe;  /* "He got me" (was 0x101c4d3c) */
    const char *standingBy4;  /* "Standing by" (was 0x101c4d40) */
    const char *stingerReady;  /* "Stinger ready" (was 0x101c4d44) */
    const char *gotItCovered3;  /* "Got it covered" (was 0x101c4d48) */
    const char *iMLockingOn2;  /* "I'm locking on" (was 0x101c4d4c) */
    const char *wedge;  /* "Wedge" (was 0x101c4d50) */
    const char *hatleft;  /* "HatLeft" (was 0x101c4d54) */
    const char *disengaging;  /* "Disengaging " (was 0x101c4d58) */
    const char *noTarget3;  /* "No target" (was 0x101c4d5c) */
    const char *thereIsNone;  /* "There is none" (was 0x101c4d60) */
    const char *flank;  /* "Flank" (was 0x101c4d64) */
    const char *heSGone;  /* "He's gone!" (was 0x101c4d68) */
    const char *thatSAKill;  /* "That's a kill" (was 0x101c4d6c) */
    const char *iLlTakeABird;  /* "I'll take a bird's eye view" (was 0x101c4d70) */
    const char *lookingAhead;  /* "Looking ahead" (was 0x101c4d74) */
    const char *joiningTheFlock;  /* "Joining the flock" (was 0x101c4d78) */
    const char *rogerFormingUp;  /* "Roger, forming up" (was 0x101c4d7c) */
    const char *helpMe;  /* "Help me!" (was 0x101c4d80) */
    const char *no2;  /* "No!" (was 0x101c4d84) */
    const char *awaiting;  /* "Awaiting..." (was 0x101c4d88) */
    const char *standingBy3;  /* "Standing by" (was 0x101c4d8c) */
    const char *ravenResponding;  /* "Raven responding" (was 0x101c4d90) */
    const char *nihilistReady;  /* "Nihilist ready" (was 0x101c4d94) */
    const char *iMAllOverThat;  /* "I'm all over that" (was 0x101c4d98) */
    const char *gotItCovered2;  /* "Got it covered" (was 0x101c4d9c) */
    const char *heSChickenFeed;  /* "He's chicken feed" (was 0x101c4da0) */
    const char *iMLockingOn;  /* "I'm locking on" (was 0x101c4da4) */
    const char *noTargetMyLord;  /* "No target, My Lord." (was 0x101c4da8) */
    const char *noCmd;  /* "No Cmd" (was 0x101c4dac) */
    const char *dispatchedToTheAlmighty;  /* "Dispatched to the Almighty!" (was 0x101c4db0) */
    const char *scanningTheVicinity;  /* "Scanning the vicinity" (was 0x101c4db4) */
    const char *multipleLights;  /* "Multiple Lights" (was 0x101c4db8) */
    const char *followingYourLead2;  /* "Following your lead" (was 0x101c4dbc) */
    const char *where;  /* "Where\077" (was 0x101c4dc0) */
    const char *godSaveMe;  /* "God save me!" (was 0x101c4dc4) */
    const char *awaitingOrders;  /* "Awaiting orders" (was 0x101c4dc8) */
    const char *templarPresent;  /* "Templar present" (was 0x101c4dcc) */
    const char *protectingTheWeak;  /* "Protecting the weak" (was 0x101c4dd0) */
    const char *smitingYourVictim;  /* "Smiting your victim" (was 0x101c4dd4) */
    const char *sc;  /* "SC" (was 0x101c4dd8) */
    const char *lfg;  /* "LFG" (was 0x101c4ddc) */
    const char *dpg;  /* "DPG" (was 0x101c4de0) */
    const char *fgc;  /* "FGC" (was 0x101c4de4) */
    const char *lac;  /* "LAC" (was 0x101c4de8) */
    const char *warningInternalFire2;  /* "warning - internal fire" (was 0x101c4dec) */
    const char *hostileTurretDestroyed2;  /* "hostile turret destroyed" (was 0x101c4df0) */
    const char *runningAwayyyyyy;  /* "running awayyyyyy" (was 0x101c4df4) */
    const char *noTargetSir2;  /* "No target sir" (was 0x101c4df8) */
    const char *hmg;  /* "HMG" (was 0x101c4dfc) */
    const char *warningPowerLoss3;  /* "warning - power loss" (was 0x101c4e00) */
    const char *hostileVehicleDestroyed2;  /* "hostile vehicle destroyed" (was 0x101c4e04) */
    const char *reportsTargetDestroyed;  /* "reports target destroyed" (was 0x101c4e08) */
    const char *rogerInFormation;  /* "Roger, in formation" (was 0x101c4e0c) */
    const char *hac;  /* "HAC" (was 0x101c4e10) */
    const char *jumpJets2;  /* "jump jets" (was 0x101c4e14) */
    const char *hostileAircraftDestroyed2;  /* "hostile aircraft destroyed" (was 0x101c4e18) */
    const char *destroyed3;  /* "destroyed" (was 0x101c4e1c) */
    const char *mac;  /* "MAC" (was 0x101c4e20) */
    const char *hostileDestroyed2;  /* "hostile destroyed" (was 0x101c4e24) */
    const char *criticalHit;  /* "critical hit" (was 0x101c4e28) */
    const char *ejecting;  /* "ejecting" (was 0x101c4e2c) */
    const char *iLlTakeALook2;  /* "I'll... take a look" (was 0x101c4e30) */
    const char *iLlProtectIt;  /* "I'll protect it" (was 0x101c4e34) */
    const char *lmg;  /* "LMG" (was 0x101c4e38) */
    const char *yikes;  /* "Yikes!" (was 0x101c4e3c) */
    const char *jumpjetFunctioning;  /* "JUMPJET FUNCTIONING" (was 0x101c4e40) */
    const char *thatSOneDeadCat;  /* "That's one dead cat!" (was 0x101c4e44) */
    const char *pressSToStandUp;  /* "PRESS 'S' TO STAND UP" (was 0x101c4e48) */
    const char *particleAccelerator2;  /* "particle accelerator" (was 0x101c4e4c) */
    const char *cockpit2;  /* "cockpit" (was 0x101c4e50) */
    const char *mouseHere;  /* "Mouse here" (was 0x101c4e54) */
    const char *autopilotNotFunctioning;  /* "AUTOPILOT NOT FUNCTIONING" (was 0x101c4e58) */
    const char *railGun2;  /* "rail gun" (was 0x101c4e5c) */
    const char *satelliteLink2;  /* "satellite link" (was 0x101c4e60) */
    const char *jumpjetNotFunctioning;  /* "JUMPJET NOT FUNCTIONING" (was 0x101c4e64) */
    const char *rockets2;  /* "rockets" (was 0x101c4e68) */
    const char *fieldGun2;  /* "field gun" (was 0x101c4e6c) */
    const char *weaponDestroyed2;  /* "weapon destroyed" (was 0x101c4e70) */
    const char *iLlGetHim;  /* "I'll...get him" (was 0x101c4e74) */
    const char *commandGear2;  /* "Command Gear 2" (was 0x101c4e78) */
    const char *lowLightSensorNotFunctioning;  /* "LOW LIGHT SENSOR NOT FUNCTIONING" (was 0x101c4e7c) */
    const char *snubCannon2;  /* "snub cannon" (was 0x101c4e80) */
    const char *handGrenade2;  /* "hand grenade" (was 0x101c4e84) */
    const char *machineGun2;  /* "machine gun" (was 0x101c4e88) */
    const char *readyForAction;  /* "Ready for action" (was 0x101c4e8c) */
    const char *autoThermOverride;  /* "Auto Therm Override" (was 0x101c4e90) */
    const char *satelliteUplinkNotFunctioning;  /* "SATELLITE UPLINK NOT FUNCTIONING" (was 0x101c4e94) */
    const char *missile2;  /* "missile" (was 0x101c4e98) */
    const char *grenadeLauncher2;  /* "grenade launcher" (was 0x101c4e9c) */
    const char *engageAtWill;  /* "Engage at Will" (was 0x101c4ea0) */
    const char *range;  /* "Range: " (was 0x101c4ea4) */
    const char *warningIncomingMissile2;  /* "warning incoming missile" (was 0x101c4ea8) */
    const char *packGun2;  /* "pack gun" (was 0x101c4eac) */
    const char *infraredSensorNotFunctioning;  /* "INFRARED SENSOR NOT FUNCTIONING" (was 0x101c4eb0) */
    const char *initiatingSatelliteLink2;  /* "initiating satellite link" (was 0x101c4eb4) */
    const char *groupFire2;  /* "group fire" (was 0x101c4eb8) */
    const char *bazooka2;  /* "bazooka" (was 0x101c4ebc) */
    const char *hydraulics2;  /* "hydraulics" (was 0x101c4ec0) */
    const char *hostileGearDestroyed2;  /* "hostile gear destroyed" (was 0x101c4ec4) */
    const char *mortar2;  /* "mortar" (was 0x101c4ec8) */
    const char *text5thAxisMovement;  /* "5th axis Movement" (was 0x101c4ecc) */
    const char *wayPoint2;  /* "Way Point:" (was 0x101c4ed0) */
    const char *noTarget2;  /* "No target" (was 0x101c4ed4) */
    const char *rightBehindYou;  /* "Right behind you" (was 0x101c4ed8) */
    const char *hpa;  /* "HPA" (was 0x101c4edc) */
    const char *ifAnythingSThereI;  /* "If anything's there, I'll find it" (was 0x101c4ee0) */
    const char *iGotItCovered;  /* "I got it covered" (was 0x101c4ee4) */
    const char *disengaging2;  /* "Disengaging " (was 0x101c4ee8) */
    const char *commandPoint4;  /* "Command Point 4" (was 0x101c4eec) */
    const char *iMInHell;  /* "I'm in hell!" (was 0x101c4ef0) */
    const char *burnBabyBurn;  /* "Burn baby burn" (was 0x101c4ef4) */
    const char *agm;  /* "AGM" (was 0x101c4ef8) */
    const char *hlc;  /* "HLC" (was 0x101c4efc) */
    const char *pyroHereHereHere;  /* "Pyro here, here, here" (was 0x101c4f00) */
    const char *agmk;  /* "AGMK" (was 0x101c4f04) */
    const char *lrg;  /* "LRG" (was 0x101c4f08) */
    const char *returnToFormation;  /* "Return to Formation" (was 0x101c4f0c) */
    const char *hfg;  /* "HFG" (was 0x101c4f10) */
    const char *lpa;  /* "LPA" (was 0x101c4f14) */
    const char *letMeAtHim;  /* "Let me at him" (was 0x101c4f18) */
    const char *hrg;  /* "HRG" (was 0x101c4f1c) */
    const char *hwg;  /* "HWG" (was 0x101c4f20) */
    const char *readyReadyReady;  /* "Ready, ready, ready" (was 0x101c4f24) */
    const char *hbzk;  /* "HBZK" (was 0x101c4f28) */
    const char *irp20;  /* "IRP20" (was 0x101c4f2c) */
    const char *rfb;  /* "RFB" (was 0x101c4f30) */
    const char *irp30;  /* "IRP30" (was 0x101c4f34) */
    const char *hhg;  /* "HHG" (was 0x101c4f38) */
    const char *slc;  /* "SLC" (was 0x101c4f3c) */
    const char *atm;  /* "ATM" (was 0x101c4f40) */
    const char *glc;  /* "GLC" (was 0x101c4f44) */
    const char *llc;  /* "LLC" (was 0x101c4f48) */
    const char *hg;  /* "HG" (was 0x101c4f4c) */
    const char *where2;  /* "Where\077" (was 0x101c4f50) */
    const char *youLead;  /* "You lead" (was 0x101c4f54) */
    const char *iLlCheckItOut;  /* "I'll check it out" (was 0x101c4f58) */
    const char *toProtectAndServe;  /* "To protect and serve" (was 0x101c4f5c) */
    const char *aiyee;  /* "Aiyee!" (was 0x101c4f60) */
    const char *shadows;  /* "Shadows" (was 0x101c4f64) */
    const char *oneLess;  /* "One less!" (was 0x101c4f68) */
    const char *damaged2;  /* "damaged" (was 0x101c4f6c) */
    const char *disabled;  /* "disabled" (was 0x101c4f70) */
    const char *gator;  /* "Gator" (was 0x101c4f74) */
    const char *bearing3;  /* "Bearing: " (was 0x101c4f78) */
    const char *destroyed5;  /* "destroyed" (was 0x101c4f7c) */
    const char *allPoints;  /* "All points" (was 0x101c4f80) */
    const char *heSAllMine;  /* "He's all mine" (was 0x101c4f84) */
    const char *point2;  /* "Point 2" (was 0x101c4f88) */
    const char *readyForAction2;  /* "Ready for action" (was 0x101c4f8c) */
    const char *voice;  /* "Voice" (was 0x101c4f90) */
    const char *point3;  /* "Point 3" (was 0x101c4f94) */
    const char *centerTorsoSelected;  /* "Center Torso Selected" (was 0x101c4f98) */
    const char *commandPoint52;  /* "COMMAND POINT 5" (was 0x101c4f9c) */
    const char *leftTorsoSelected;  /* "Left Torso Selected" (was 0x101c4fa0) */
    const char *headSelected;  /* "Head Selected" (was 0x101c4fa4) */
    const char *rightTorsoSelected;  /* "Right Torso Selected" (was 0x101c4fa8) */
    const char *rightLegSelected;  /* "Right Leg Selected" (was 0x101c4fac) */
    const char *leftLegSelected;  /* "Left Leg Selected" (was 0x101c4fb0) */
    const char *screamWhere;  /* "<scream> Where\077" (was 0x101c4fb4) */
    const char *rightArmSelected;  /* "Right Arm Selected" (was 0x101c4fb8) */
    const char *leftArmSelected;  /* "Left Arm Selected" (was 0x101c4fbc) */
    const char *commandSquad2;  /* "COMMAND SQUAD" (was 0x101c4fc0) */
    const char *on;  /* "On" (was 0x101c4fc4) */
    const char *downUpMovement;  /* "Down/Up Movement" (was 0x101c4fc8) */
    const char *keyboard;  /* "keyboard" (was 0x101c4fcc) */
    const char *noPlaceToHideSir;  /* "No place to hide sir" (was 0x101c4fd0) */
    const char *mouse3;  /* "Mouse" (was 0x101c4fd4) */
    const char *accept;  /* "Accept" (was 0x101c4fd8) */
    const char *keyboard2;  /* "Keyboard" (was 0x101c4fdc) */
    const char *splashDamageOn;  /* "Splash Damage ON" (was 0x101c4fe0) */
    const char *noRequest;  /* "NO REQUEST" (was 0x101c4fe4) */
    const char *reevesHere;  /* "Reeves here." (was 0x101c4fe8) */
    const char *noWhereToRunNo;  /* "No where to run, no where to hide" (was 0x101c4fec) */
    const char *reevesHere2;  /* "Reeves here.." (was 0x101c4ff0) */
    const char *iVeGotEm;  /* "I've got'em." (was 0x101c4ff4) */
    const char *itSCovered;  /* "It's covered." (was 0x101c4ff8) */
    const char *flankingSir;  /* "Flanking Sir." (was 0x101c4ffc) */
    const char *changeFormation2;  /* "CHANGE FORMATION" (was 0x101c5000) */
    const char *squadMate4Channel;  /* "SQUAD MATE 4 CHANNEL" (was 0x101c5004) */
    const char *enRoute;  /* "En Route " (was 0x101c5008) */
    const char *squadMate1Channel;  /* "SQUAD MATE 1 CHANNEL" (was 0x101c500c) */
    const char *maydayMayday;  /* "Mayday-Mayday" (was 0x101c5010) */
    const char *hatdown;  /* "HatDown" (was 0x101c5014) */
    const char *lineAstern;  /* "Line Astern" (was 0x101c5018) */
    const char *fireDetected;  /* "fire detected" (was 0x101c501c) */
    const char *noCoverSir3;  /* "No cover, Sir" (was 0x101c5020) */
    const char *gearDamageCritical;  /* "gear damage critical" (was 0x101c5024) */
    const char *leg;  /* "leg" (was 0x101c5028) */
    const char *ifYouHaveChangedYour;  /* "If you have changed your joystick configurat" (was 0x101c502c) */
    const char *doesNotExist;  /* "does not exist.\n\n" (was 0x101c5030) */
    const char *particleAccelerator;  /* "particle accelerator" (was 0x101c5034) */
    const char *cockpit;  /* "cockpit" (was 0x101c5038) */
    const char *laser;  /* "laser" (was 0x101c503c) */
    const char *head;  /* "head" (was 0x101c5040) */
    const char *echelonLeft;  /* "Echelon Left" (was 0x101c5044) */
    const char *autoCannon;  /* "auto cannon" (was 0x101c5048) */
    const char *torsoLocked;  /* "torso locked" (was 0x101c504c) */
    const char *torso;  /* "torso" (was 0x101c5050) */
    const char *missile;  /* "missile" (was 0x101c5054) */
    const char *grenadeLauncher;  /* "grenade launcher" (was 0x101c5058) */
    const char *snubCannon;  /* "snub cannon" (was 0x101c505c) */
    const char *handGrenade;  /* "hand grenade" (was 0x101c5060) */
    const char *machineGun;  /* "machine gun" (was 0x101c5064) */
    const char *bearing2;  /* "Bearing: " (was 0x101c5068) */
    const char *rockets;  /* "rockets" (was 0x101c506c) */
    const char *fieldGun;  /* "field gun" (was 0x101c5070) */
    const char *weaponDestroyed;  /* "weapon destroyed" (was 0x101c5074) */
    const char *railGun;  /* "rail gun" (was 0x101c5078) */
    const char *satelliteLink;  /* "satellite link" (was 0x101c507c) */
    const char *warningInternalFire;  /* "warning - internal fire" (was 0x101c5080) */
    const char *hostileTurretDestroyed;  /* "hostile turret destroyed" (was 0x101c5084) */
    const char *commandPoint5;  /* "Command Point 5" (was 0x101c5088) */
    const char *hydraulics;  /* "hydraulics" (was 0x101c508c) */
    const char *hostileGearDestroyed;  /* "hostile gear destroyed" (was 0x101c5090) */
    const char *mortar;  /* "mortar" (was 0x101c5094) */
    const char *initiatingSatelliteLink;  /* "initiating satellite link" (was 0x101c5098) */
    const char *groupFire;  /* "group fire" (was 0x101c509c) */
    const char *bazooka;  /* "bazooka" (was 0x101c50a0) */
    const char *warningIncomingMissile;  /* "warning incoming missile" (was 0x101c50a4) */
    const char *packGun;  /* "pack gun" (was 0x101c50a8) */
    const char *hatLeft;  /* "Hat Left" (was 0x101c50ac) */
    const char *damageCritical;  /* "Damage critical" (was 0x101c50b0) */
    const char *hostileDestroyed;  /* "hostile destroyed" (was 0x101c50b4) */
    const char *enemyDown2;  /* "Enemy down" (was 0x101c50b8) */
    const char *jumpJets;  /* "jump jets" (was 0x101c50bc) */
    const char *hostileAircraftDestroyed;  /* "hostile aircraft destroyed" (was 0x101c50c0) */
    const char *thereIsNoTarget;  /* "There is no target" (was 0x101c50c4) */
    const char *warningPowerLoss2;  /* "warning - power loss" (was 0x101c50c8) */
    const char *hostileVehicleDestroyed;  /* "hostile vehicle destroyed" (was 0x101c50cc) */
    const char *returningToFormation2;  /* "Returning to formation" (was 0x101c50d0) */
    const char *attackingYourTarget;  /* "Attacking your target" (was 0x101c50d4) */
    const char *onDevice;  /* "on device" (was 0x101c50d8) */
    const char *readySir;  /* "Ready sir" (was 0x101c50dc) */
    const char *theInputChannel;  /* "The input channel" (was 0x101c50e0) */
    const char *scoutingAhead;  /* "Scouting ahead" (was 0x101c50e4) */
    const char *pushOkToDisableThis;  /* "Push OK to disable this device and continue," (was 0x101c50e8) */
    const char *defendingYourTarget;  /* "Defending your target." (was 0x101c50ec) */
    const char *reconfigureYourCockpitControlsWithou;  /* "reconfigure your Cockpit Controls without us" (was 0x101c50f0) */
    const char *leftRightHeadRoll;  /* "Left/Right Head Roll" (was 0x101c50f4) */
    const char *toEliminateTheProblemYou;  /* "To eliminate the problem, you should check t" (was 0x101c50f8) */
    const char *doesNotExistOrIs;  /* "does not exist or is not configured properly" (was 0x101c50fc) */
    const char *taggerOnLine;  /* "Tagger on-line" (was 0x101c5100) */
    const char *theInputDevice;  /* "The input device" (was 0x101c5104) */
    const char *getCover;  /* "Get cover" (was 0x101c5108) */
    const char *joystickAutoCenter;  /* "Joystick Auto Center" (was 0x101c510c) */
    const char *off;  /* "Off" (was 0x101c5110) */
    const char *return2;  /* "Return" (was 0x101c5114) */
    const char *thereIsNoWhereTo;  /* "there is no where to hide" (was 0x101c5118) */
    const char *getToCover;  /* "Get to cover" (was 0x101c511c) */
    const char *x2;  /* "x" (was 0x101c5120) */
    const char *affine;  /* "Affine" (was 0x101c5124) */
    const char *where3;  /* "Where\077" (was 0x101c5128) */
    const char *requestFireSupport;  /* "Request Fire-Support" (was 0x101c512c) */
    const char *engageAtWill2;  /* "Engage at Will" (was 0x101c5130) */
    const char *noFormation;  /* "No Formation" (was 0x101c5134) */
    const char *leftButton;  /* "Left button" (was 0x101c5138) */
    const char *middleButton;  /* "Middle button" (was 0x101c513c) */
    const char *errorProfilingVideoModes;  /* "Error profiling video modes." (was 0x101c5140) */
    const char *rightButton;  /* "Right button" (was 0x101c5144) */
    const char *pleaseInsertHeavyGearCd;  /* "\nPlease insert the Heavy Gear CD" (was 0x101c5148) */
    const char *insufficientMemoryAvailable;  /* "Insufficient memory available." (was 0x101c514c) */
    const char *status;  /* "Status:" (was 0x101c5150) */
    const char *rudderMovement;  /* "Rudder Movement" (was 0x101c5154) */
    const char *noMessage;  /* "NO MESSAGE             " (was 0x101c5158) */
    const char *squadMate6Channel;  /* "SQUAD MATE 6 CHANNEL" (was 0x101c515c) */
    const char *mainMenu;  /* "MAIN MENU" (was 0x101c5160) */
    const char *coverWhatCover;  /* "Cover\077 What cover\077" (was 0x101c5164) */
    const char *heavyGearIsAlreadyRunning;  /* "Heavy Gear is already running." (was 0x101c5168) */
    const char *heavyGearError;  /* "Heavy Gear Error" (was 0x101c516c) */
    const char *nothingToGiveCover;  /* "Nothing to give cover" (was 0x101c5170) */
    const char *no;  /* "No" (was 0x101c5280) */
    const char *text6thAxisMovement;  /* "6th axis Movement" (was 0x101c5284) */
    const char *noSquadMates;  /* "NO SQUAD MATES" (was 0x101c5288) */
    const char *x;  /* "x" (was 0x101c528c) */
    const char *commandChannel;  /* "COMMAND CHANNEL" (was 0x101c5290) */
} TranslatedTexts;

extern TranslatedTexts g_text;

#endif
