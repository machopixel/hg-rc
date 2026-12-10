/*
 * The data tables of HGSHELL 1.2 that the gear lists, the gear view, the combat priority (gear.cpp) and the
 * territory map of the squad briefing (screens_squad.cpp) read, copied from hgshell.dll 1.2 (image base 0x10000000).
 */
#include "gear.h"

/* 0x101aff98: the part types (0xaa-byte records): the short name at +0 (looked up in the text table) and the
 * kind at +0x6c (5 .. 10 the weapons) */
const ShellPartType g_shellPartTypes[SHELL_PART_TYPES] = {
    {"", 0}, /* 0 */
    {"", 0}, /* 1 */
    {"", 0}, /* 2 */
    {"", 0}, /* 3 */
    {"", 0}, /* 4 */
    {"", 0}, /* 5 */
    {"", 0}, /* 6 */
    {"", 0}, /* 7 */
    {"", 0}, /* 8 */
    {"", 0}, /* 9 */
    {"", 0}, /* 10 */
    {"", 0}, /* 11 */
    {"", 0}, /* 12 */
    {"", 0}, /* 13 */
    {"", 0}, /* 14 */
    {"", 0}, /* 15 */
    {"", 1}, /* 16 */
    {"", 1}, /* 17 */
    {"", 1}, /* 18 */
    {"", 1}, /* 19 */
    {"", 1}, /* 20 */
    {"", 1}, /* 21 */
    {"", 1}, /* 22 */
    {"", 1}, /* 23 */
    {"", 1}, /* 24 */
    {"", 1}, /* 25 */
    {"", 1}, /* 26 */
    {"", 1}, /* 27 */
    {"", 1}, /* 28 */
    {"", 1}, /* 29 */
    {"", 1}, /* 30 */
    {"", 1}, /* 31 */
    {"", 2}, /* 32 */
    {"", 2}, /* 33 */
    {"", 2}, /* 34 */
    {"", 2}, /* 35 */
    {"", 2}, /* 36 */
    {"", 2}, /* 37 */
    {"", 2}, /* 38 */
    {"", 2}, /* 39 */
    {"", 2}, /* 40 */
    {"", 2}, /* 41 */
    {"", 2}, /* 42 */
    {"", 2}, /* 43 */
    {"", 2}, /* 44 */
    {"", 2}, /* 45 */
    {"", 2}, /* 46 */
    {"", 2}, /* 47 */
    {"", 3}, /* 48 */
    {"", 3}, /* 49 */
    {"", 3}, /* 50 */
    {"", 3}, /* 51 */
    {"", 3}, /* 52 */
    {"", 3}, /* 53 */
    {"", 3}, /* 54 */
    {"", 3}, /* 55 */
    {"", 3}, /* 56 */
    {"", 3}, /* 57 */
    {"", 3}, /* 58 */
    {"", 3}, /* 59 */
    {"", 3}, /* 60 */
    {"", 3}, /* 61 */
    {"", 3}, /* 62 */
    {"", 3}, /* 63 */
    {"", 4}, /* 64 */
    {"", 4}, /* 65 */
    {"", 4}, /* 66 */
    {"", 4}, /* 67 */
    {"", 4}, /* 68 */
    {"", 4}, /* 69 */
    {"", 4}, /* 70 */
    {"", 4}, /* 71 */
    {"", 4}, /* 72 */
    {"", 4}, /* 73 */
    {"", 4}, /* 74 */
    {"", 4}, /* 75 */
    {"", 4}, /* 76 */
    {"", 4}, /* 77 */
    {"", 4}, /* 78 */
    {"", 4}, /* 79 */
    {"LAC", 5}, /* 80 */
    {"MAC", 5}, /* 81 */
    {"HAC", 5}, /* 82 */
    {"LFG", 5}, /* 83 */
    {"SC", 5}, /* 84 */
    {"FGC", 5}, /* 85 */
    {"LGL", 5}, /* 86 */
    {"HGL", 5}, /* 87 */
    {"LRG", 5}, /* 88 */
    {"LMG", 5}, /* 89 */
    {"HMG", 5}, /* 90 */
    {"APGL", 7}, /* 91 */
    {"LRP 8", 6}, /* 92 */
    {"LRP 16", 6}, /* 93 */
    {"LRP 24", 6}, /* 94 */
    {"LRP 32", 6}, /* 95 */
    {"MRP 9", 6}, /* 96 */
    {"MRP 18", 6}, /* 97 */
    {"MRP 36", 6}, /* 98 */
    {"IRP 10", 6}, /* 99 */
    {"IRP 20", 6}, /* 100 */
    {"IRP 30", 6}, /* 101 */
    {"ATM", 8}, /* 102 */
    {"AGM", 8}, /* 103 */
    {"LMG", 5}, /* 104 */
    {"HMG", 5}, /* 105 */
    {"APGL", 7}, /* 106 */
    {"LRP 8", 6}, /* 107 */
    {"LRP 16", 6}, /* 108 */
    {"LRP 24", 6}, /* 109 */
    {"LRP 32", 6}, /* 110 */
    {"MRP 9", 6}, /* 111 */
    {"MRP 18", 6}, /* 112 */
    {"MRP 36", 6}, /* 113 */
    {"IRP 10", 6}, /* 114 */
    {"IRP 20", 6}, /* 115 */
    {"IRP 30", 6}, /* 116 */
    {"ATM", 8}, /* 117 */
    {"AGM", 8}, /* 118 */
    {"HRP 24", 6}, /* 119 */
    {"HRP 48", 6}, /* 120 */
    {"HG", 7}, /* 121 */
    {"HWG", 7}, /* 122 */
    {"HHG", 7}, /* 123 */
    {"LBZK", 9}, /* 124 */
    {"MBZK", 9}, /* 125 */
    {"HBZK", 9}, /* 126 */
    {"RFB", 9}, /* 127 */
    {"SLC", 10}, /* 128 */
    {"LLC", 10}, /* 129 */
    {"HLC", 10}, /* 130 */
    {"LPA", 10}, /* 131 */
    {"GLC", 10}, /* 132 */
    {"APM", 8}, /* 133 */
    {"LGM", 8}, /* 134 */
    {"HGM", 8}, /* 135 */
    {"AGMK", 8}, /* 136 */
    {"LMG", 5}, /* 137 */
    {"HMG", 5}, /* 138 */
    {"APGL", 7}, /* 139 */
    {"LRP 8", 6}, /* 140 */
    {"LRP 16", 6}, /* 141 */
    {"LRP 24", 6}, /* 142 */
    {"LRP 32", 6}, /* 143 */
    {"MRP 9", 6}, /* 144 */
    {"MRP 18", 6}, /* 145 */
    {"MRP 36", 6}, /* 146 */
    {"IRP 10", 6}, /* 147 */
    {"IRP 20", 6}, /* 148 */
    {"IRP 30", 6}, /* 149 */
    {"ATM", 8}, /* 150 */
    {"AGM", 8}, /* 151 */
    {"LAC", 5}, /* 152 */
    {"MAC", 5}, /* 153 */
    {"HAC", 5}, /* 154 */
    {"LFG", 5}, /* 155 */
    {"SC", 5}, /* 156 */
    {"FGC", 5}, /* 157 */
    {"LGL", 5}, /* 158 */
    {"HGL", 5}, /* 159 */
    {"SLC", 10}, /* 160 */
    {"LLC", 10}, /* 161 */
    {"LRG", 5}, /* 162 */
    {"LPA", 10}, /* 163 */
    {"GLC", 10}, /* 164 */
    {"LGM", 8}, /* 165 */
    {"HGM", 8}, /* 166 */
    {"LAC", 5}, /* 167 */
    {"MAC", 5}, /* 168 */
    {"HAC", 5}, /* 169 */
    {"LFG", 5}, /* 170 */
    {"SC", 5}, /* 171 */
    {"FGC", 5}, /* 172 */
    {"LGL", 5}, /* 173 */
    {"HGL", 5}, /* 174 */
    {"SLC", 10}, /* 175 */
    {"LLC", 10}, /* 176 */
    {"LRG", 5}, /* 177 */
    {"LPA", 10}, /* 178 */
    {"GLC", 10}, /* 179 */
    {"LBZK", 9}, /* 180 */
    {"MBZK", 9}, /* 181 */
    {"HBZK", 9}, /* 182 */
    {"RFB", 9}, /* 183 */
    {"HLC", 10}, /* 184 */
    {"HPA", 10}, /* 185 */
    {"LMG", 5}, /* 186 */
    {"HMG", 5}, /* 187 */
    {"APM", 8}, /* 188 */
    {"APGL", 7}, /* 189 */
    {"LAC", 5}, /* 190 */
    {"MAC", 5}, /* 191 */
    {"HAC", 5}, /* 192 */
    {"LFG", 5}, /* 193 */
    {"SC", 5}, /* 194 */
    {"FGC", 5}, /* 195 */
    {"LGL", 5}, /* 196 */
    {"HGL", 5}, /* 197 */
    {"SLC", 10}, /* 198 */
    {"LLC", 10}, /* 199 */
    {"LRG", 5}, /* 200 */
    {"LPA", 10}, /* 201 */
    {"GLC", 10}, /* 202 */
    {"LBZK", 9}, /* 203 */
    {"MBZK", 9}, /* 204 */
    {"HBZK", 9}, /* 205 */
    {"RFB", 9}, /* 206 */
    {"HLC", 10}, /* 207 */
    {"HPA", 10}, /* 208 */
    {"LGM", 8}, /* 209 */
    {"HGM", 8}, /* 210 */
    {"LRP 8", 6}, /* 211 */
    {"LRP 16", 6}, /* 212 */
    {"LRP 24", 6}, /* 213 */
    {"LRP 32", 6}, /* 214 */
    {"MRP 9", 6}, /* 215 */
    {"MRP 18", 6}, /* 216 */
    {"MRP 36", 6}, /* 217 */
    {"HRP 24", 6}, /* 218 */
    {"HRP 48", 6}, /* 219 */
    {"IRP 10", 6}, /* 220 */
    {"IRP 20", 6}, /* 221 */
    {"IRP 30", 6}, /* 222 */
    {"ATM", 8}, /* 223 */
    {"APM", 8}, /* 224 */
    {"APGL", 7}, /* 225 */
    {"LAC", 5}, /* 226 */
    {"MAC", 5}, /* 227 */
    {"HAC", 5}, /* 228 */
    {"LFG", 5}, /* 229 */
    {"SC", 5}, /* 230 */
    {"FGC", 5}, /* 231 */
    {"LGL", 5}, /* 232 */
    {"HGL", 5}, /* 233 */
    {"SLC", 10}, /* 234 */
    {"LLC", 10}, /* 235 */
    {"LRG", 5}, /* 236 */
    {"LPA", 10}, /* 237 */
    {"GLC", 10}, /* 238 */
    {"LBZK", 9}, /* 239 */
    {"MBZK", 9}, /* 240 */
    {"HBZK", 9}, /* 241 */
    {"RFB", 9}, /* 242 */
    {"HLC", 10}, /* 243 */
    {"HPA", 10}, /* 244 */
    {"LMG", 5}, /* 245 */
    {"HMG", 5}, /* 246 */
    {"APM", 8}, /* 247 */
    {"APGL", 7}, /* 248 */
    {"LAC", 5}, /* 249 */
    {"MAC", 5}, /* 250 */
    {"HAC", 5}, /* 251 */
    {"LFG", 5}, /* 252 */
    {"SC", 5}, /* 253 */
    {"FGC", 5}, /* 254 */
    {"LGL", 5}, /* 255 */
    {"HGL", 5}, /* 256 */
    {"SLC", 10}, /* 257 */
    {"LLC", 10}, /* 258 */
    {"LRG", 5}, /* 259 */
    {"LPA", 10}, /* 260 */
    {"GLC", 10}, /* 261 */
    {"LBZK", 9}, /* 262 */
    {"MBZK", 9}, /* 263 */
    {"HBZK", 9}, /* 264 */
    {"RFB", 9}, /* 265 */
    {"HLC", 10}, /* 266 */
    {"HPA", 10}, /* 267 */
    {"LGM", 8}, /* 268 */
    {"HGM", 8}, /* 269 */
    {"LRP 8", 6}, /* 270 */
    {"LRP 16", 6}, /* 271 */
    {"LRP 24", 6}, /* 272 */
    {"LRP 32", 6}, /* 273 */
    {"MRP 9", 6}, /* 274 */
    {"MRP 18", 6}, /* 275 */
    {"MRP 36", 6}, /* 276 */
    {"HRP 24", 6}, /* 277 */
    {"HRP 48", 6}, /* 278 */
    {"IRP 10", 6}, /* 279 */
    {"IRP 20", 6}, /* 280 */
    {"IRP 30", 6}, /* 281 */
    {"ATM", 8}, /* 282 */
    {"APM", 8}, /* 283 */
    {"APGL", 7}, /* 284 */
    {"LAC", 5}, /* 285 */
    {"MAC", 5}, /* 286 */
    {"HAC", 5}, /* 287 */
    {"LFG", 5}, /* 288 */
    {"SC", 5}, /* 289 */
    {"FGC", 5}, /* 290 */
    {"LGL", 5}, /* 291 */
    {"HGL", 5}, /* 292 */
    {"SLC", 10}, /* 293 */
    {"LLC", 10}, /* 294 */
    {"LRG", 5}, /* 295 */
    {"LPA", 10}, /* 296 */
    {"GLC", 10}, /* 297 */
    {"LBZK", 9}, /* 298 */
    {"MBZK", 9}, /* 299 */
    {"HBZK", 9}, /* 300 */
    {"RFB", 9}, /* 301 */
    {"HLC", 10}, /* 302 */
    {"HPA", 10}, /* 303 */
    {"LMG", 5}, /* 304 */
    {"HMG", 5}, /* 305 */
    {"APM", 8}, /* 306 */
    {"APGL", 7}, /* 307 */
    {"LAC", 5}, /* 308 */
    {"MAC", 5}, /* 309 */
    {"HAC", 5}, /* 310 */
    {"LFG", 5}, /* 311 */
    {"SC", 5}, /* 312 */
    {"FGC", 5}, /* 313 */
    {"LGL", 5}, /* 314 */
    {"HGL", 5}, /* 315 */
    {"SLC", 10}, /* 316 */
    {"LLC", 10}, /* 317 */
    {"LRG", 5}, /* 318 */
    {"LPA", 10}, /* 319 */
    {"GLC", 10}, /* 320 */
    {"LBZK", 9}, /* 321 */
    {"MBZK", 9}, /* 322 */
    {"HBZK", 9}, /* 323 */
    {"RGB", 9}, /* 324 */
    {"HLC", 10}, /* 325 */
    {"HPA", 10}, /* 326 */
    {"LGM", 8}, /* 327 */
    {"HGM", 8}, /* 328 */
    {"LRP 8", 6}, /* 329 */
    {"LRP 16", 6}, /* 330 */
    {"LRP 24", 6}, /* 331 */
    {"LRP 32", 6}, /* 332 */
    {"MRP 9", 6}, /* 333 */
    {"MRP 18", 6}, /* 334 */
    {"MRP 36", 6}, /* 335 */
    {"HRP 24", 6}, /* 336 */
    {"HRP 48", 6}, /* 337 */
    {"IRP 10", 6}, /* 338 */
    {"IRP 20", 6}, /* 339 */
    {"IRP 30", 6}, /* 340 */
    {"ATM", 8}, /* 341 */
    {"APM", 8}, /* 342 */
    {"APGL", 7}, /* 343 */
    {"LAC", 5}, /* 344 */
    {"MAC", 5}, /* 345 */
    {"HAC", 5}, /* 346 */
    {"LFG", 5}, /* 347 */
    {"SC", 5}, /* 348 */
    {"FGC", 5}, /* 349 */
    {"LGL", 5}, /* 350 */
    {"HGL", 5}, /* 351 */
    {"SLC", 10}, /* 352 */
    {"LLC", 10}, /* 353 */
    {"LRG", 5}, /* 354 */
    {"LPA", 10}, /* 355 */
    {"GLC", 10}, /* 356 */
    {"LGM", 8}, /* 357 */
    {"HGM", 8}, /* 358 */
    {"LAC", 5}, /* 359 */
    {"MAC", 5}, /* 360 */
    {"HAC", 5}, /* 361 */
    {"LFG", 5}, /* 362 */
    {"SC", 5}, /* 363 */
    {"FGC", 5}, /* 364 */
    {"LGL", 5}, /* 365 */
    {"HGL", 5}, /* 366 */
    {"SLC", 10}, /* 367 */
    {"LLC", 10}, /* 368 */
    {"LRG", 5}, /* 369 */
    {"LPA", 10}, /* 370 */
    {"GLC", 10}, /* 371 */
    {"LBZK", 9}, /* 372 */
    {"MBZK", 9}, /* 373 */
    {"HBZK", 9}, /* 374 */
    {"RFB", 9}, /* 375 */
    {"HLC", 10}, /* 376 */
    {"HPA", 10}, /* 377 */
    {"LRP 8", 6}, /* 378 */
    {"LRP 16", 6}, /* 379 */
    {"LRP 24", 6}, /* 380 */
    {"LRP 32", 6}, /* 381 */
    {"MRP 9", 6}, /* 382 */
    {"MRP 18", 6}, /* 383 */
    {"MRP 36", 6}, /* 384 */
    {"HRP 24", 6}, /* 385 */
    {"HRP 48", 6}, /* 386 */
    {"IRP 10", 6}, /* 387 */
    {"IRP 20", 6}, /* 388 */
    {"IRP 30", 6}, /* 389 */
    {"ATM", 8}, /* 390 */
    {"AGM", 8}, /* 391 */
    {"LMG", 5}, /* 392 */
    {"HMG", 5}, /* 393 */
    {"APM", 8}, /* 394 */
    {"APGL", 7}, /* 395 */
    {"LAC", 5}, /* 396 */
    {"MAC", 5}, /* 397 */
    {"HAC", 5}, /* 398 */
    {"LFG", 5}, /* 399 */
    {"SC", 5}, /* 400 */
    {"FGC", 5}, /* 401 */
    {"LGL", 5}, /* 402 */
    {"HGL", 5}, /* 403 */
    {"SLC", 10}, /* 404 */
    {"LLC", 10}, /* 405 */
    {"LRG", 5}, /* 406 */
    {"LPA", 10}, /* 407 */
    {"GLC", 10}, /* 408 */
    {"LBZK", 9}, /* 409 */
    {"MBZK", 9}, /* 410 */
    {"HBZK", 9}, /* 411 */
    {"RFB", 9}, /* 412 */
    {"HLC", 10}, /* 413 */
    {"HPA", 10}, /* 414 */
    {"LRP 8", 6}, /* 415 */
    {"LRP 16", 6}, /* 416 */
    {"LRP 24", 6}, /* 417 */
    {"LRP 32", 6}, /* 418 */
    {"MRP 9", 6}, /* 419 */
    {"MRP 18", 6}, /* 420 */
    {"MRP 36", 6}, /* 421 */
    {"HRP 24", 6}, /* 422 */
    {"HRP 48", 6}, /* 423 */
    {"IRP 10", 6}, /* 424 */
    {"IRP 20", 6}, /* 425 */
    {"IRP 30", 6}, /* 426 */
    {"ATM", 8}, /* 427 */
    {"AGM", 8}, /* 428 */
    {"LMG", 5}, /* 429 */
    {"HMG", 5}, /* 430 */
    {"APM", 8}, /* 431 */
    {"APGL", 7}, /* 432 */
    {"LAC", 5}, /* 433 */
    {"MAC", 5}, /* 434 */
    {"HAC", 5}, /* 435 */
    {"LFG", 5}, /* 436 */
    {"SC", 5}, /* 437 */
    {"FGC", 5}, /* 438 */
    {"LGL", 5}, /* 439 */
    {"HGL", 5}, /* 440 */
    {"SLC", 10}, /* 441 */
    {"LLC", 10}, /* 442 */
    {"LRG", 5}, /* 443 */
    {"LPA", 10}, /* 444 */
    {"GLC", 10}, /* 445 */
    {"LBZK", 9}, /* 446 */
    {"MBZK", 9}, /* 447 */
    {"HBZK", 9}, /* 448 */
    {"RFB", 9}, /* 449 */
    {"HLC", 10}, /* 450 */
    {"HPA", 10}, /* 451 */
    {"LRP 8", 6}, /* 452 */
    {"LRP 16", 6}, /* 453 */
    {"LRP 24", 6}, /* 454 */
    {"LRP 32", 6}, /* 455 */
    {"MRP 9", 6}, /* 456 */
    {"MRP 18", 6}, /* 457 */
    {"MRP 36", 6}, /* 458 */
    {"HRP 24", 6}, /* 459 */
    {"HRP 48", 6}, /* 460 */
    {"IRP 10", 6}, /* 461 */
    {"IRP 20", 6}, /* 462 */
    {"IRP 30", 6}, /* 463 */
    {"ATM", 8}, /* 464 */
    {"AGM", 8}, /* 465 */
    {"LMG", 5}, /* 466 */
    {"HMG", 5}, /* 467 */
    {"APM", 8}, /* 468 */
    {"APGL", 7}, /* 469 */
};

/* 0x101eec48: the combat priority each part type needs */
const int32_t g_shellPartPriority[SHELL_PART_TYPES] = {
    0, 9, 0, 5, 13, 9, 22, 18, 0, 8, 0, 6, 13, 9, 22, 16,
    0, 7, 0, 4, 12, 8, 21, 18, 0, 7, 0, 5, 12, 8, 21, 16,
    0, 9, 0, 5, 13, 9, 22, 18, 0, 8, 0, 6, 13, 9, 22, 16,
    0, 9, 0, 5, 13, 9, 22, 18, 0, 8, 0, 6, 13, 9, 22, 16,
    0, 9, 0, 5, 13, 9, 22, 18, 0, 8, 0, 6, 13, 9, 22, 16,
    0, 2, 4, 26, 7, 2, 3, 12, 26, 0, 0, 0, 0, 0, 0, 2,
    4, 5, 6, 3, 4, 5, 15, 11, 0, 0, 0, 0, 0, 0, 2, 4,
    5, 6, 3, 4, 5, 15, 11, 7, 8, 0, 18, 9, 4, 13, 20, 10,
    24, 23, 24, 22, 26, 2, 6, 8, 20, 0, 0, 0, 0, 0, 0, 2,
    4, 5, 6, 3, 4, 5, 15, 11, 0, 2, 4, 18, 7, 2, 3, 12,
    24, 23, 26, 22, 25, 6, 8, 0, 2, 4, 18, 7, 2, 3, 12, 24,
    23, 26, 22, 25, 4, 13, 20, 10, 24, 26, 0, 0, 2, 0, 0, 2,
    4, 18, 7, 2, 3, 12, 24, 23, 26, 22, 25, 4, 13, 20, 10, 24,
    26, 6, 8, 0, 0, 0, 2, 4, 5, 6, 7, 8, 3, 4, 5, 15,
    2, 0, 0, 2, 4, 18, 7, 2, 3, 12, 24, 23, 26, 22, 25, 4,
    13, 16, 10, 24, 26, 0, 0, 2, 0, 0, 2, 4, 18, 7, 2, 3,
    12, 24, 23, 26, 22, 25, 4, 13, 20, 10, 24, 26, 6, 8, 0, 0,
    0, 2, 4, 5, 6, 7, 8, 3, 4, 5, 15, 2, 0, 0, 2, 4,
    18, 7, 2, 3, 12, 24, 23, 26, 22, 25, 4, 13, 20, 10, 11, 26,
    0, 0, 2, 0, 0, 2, 4, 18, 7, 2, 3, 12, 24, 23, 26, 22,
    25, 4, 13, 20, 10, 24, 26, 2, 8, 0, 0, 0, 2, 4, 5, 6,
    7, 8, 3, 4, 5, 15, 2, 0, 0, 2, 4, 18, 7, 2, 3, 12,
    24, 23, 26, 22, 25, 6, 8, 0, 2, 4, 18, 7, 2, 3, 12, 24,
    23, 26, 22, 25, 4, 13, 20, 10, 24, 26, 0, 0, 0, 2, 4, 5,
    6, 7, 8, 3, 4, 5, 15, 11, 0, 0, 2, 0, 0, 2, 4, 18,
    7, 2, 3, 12, 24, 23, 26, 22, 25, 4, 13, 20, 10, 24, 26, 0,
    0, 0, 2, 4, 5, 6, 7, 8, 3, 4, 5, 15, 11, 0, 0, 2,
    0, 0, 2, 4, 18, 7, 2, 3, 12, 24, 23, 26, 22, 25, 4, 13,
    20, 10, 24, 26, 0, 0, 0, 2, 4, 5, 6, 7, 8, 3, 4, 5,
    15, 11, 0, 0, 2, 0,
};

/* 0x101ef3a0: the combat priority of a weapon or system level (indexes 6 .. 0x2f from the part words) */
const int32_t g_shellPriorityLevels[SHELL_PRIORITY_LEVELS] = {
    0, 0, 18, 0, 0, 0, 0, 2, 5, 9, 0, 0, 13, 8, 0, 0,
    8, 4, 19, 0, 3, 8, 0, 8, 0, 0, 8, 4, 19, 0, 3, 8,
    0, 8, 0, 0, 5, 2, 3, 4, 7, 16, 9, 17, 13, 0, 0, 0,
};

/* 0x101c40f0: the 25 stock gears (13 bytes each) */
const char g_shellStockGears[SHELL_STOCK_GEARS][13] = {
    "GACHEETA.GDF",
    "GBCHEETA.GDF",
    "GDHUNTER.GDF",
    "GFJAGUAR.GDF",
    "GEHUNTER.GDF",
    "GCGRIZLY.GDF",
    "GGKODIAK.GDF",
    "SAMAMOTH.GDF",
    "GACHFANG.GDF",
    "GBASSALT.GDF",
    "GCDESTRO.GDF",
    "GFPREDAT.GDF",
    "GQIGUANA.GDF",
    "GOGILA0A.GDF",
    "GRJAGERA.GDF",
    "GNMAMBAA.GDF",
    "GPGMAMBA.GDF",
    "GTSCOBRA.GDF",
    "GSKCOBRA.GDF",
    "SNNAGA0A.GDF",
    "GQCOMNDO.GDF",
    "GRGRENAD.GDF",
    "GTSTRIKE.GDF",
    "SNLONGFA.GDF",
    "GNLONGFA.GDF",
};

/* 0x101af0a0: the territory of the story at each mission (19 regions, the north's share of each) */
const float g_shellTerritory[SHELL_TERRITORY_MISSIONS][0x13] = {
    {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {0.51f, 0.5f, 0.51f, 0.52f, 0.52f, 0.51f, 0.5f, 0.5f, 0.5f, 0.5f, 0.51f, 0.52f, 0.51f, 0.49f, 0.48f, 0.48f, 0.5f, 0.51f, 0.5f},
    {0.51f, 0.5f, 0.51f, 0.52f, 0.52f, 0.51f, 0.5f, 0.5f, 0.5f, 0.5f, 0.51f, 0.52f, 0.51f, 0.49f, 0.48f, 0.48f, 0.5f, 0.51f, 0.5f},
    {0.51f, 0.5f, 0.51f, 0.52f, 0.52f, 0.51f, 0.5f, 0.5f, 0.5f, 0.5f, 0.51f, 0.52f, 0.51f, 0.49f, 0.48f, 0.48f, 0.5f, 0.51f, 0.5f},
    {0.51f, 0.52f, 0.53f, 0.54f, 0.53f, 0.52f, 0.52f, 0.51f, 0.51f, 0.5f, 0.51f, 0.52f, 0.51f, 0.49f, 0.5f, 0.51f, 0.52f, 0.53f, 0.52f},
    {0.52f, 0.53f, 0.54f, 0.55f, 0.54f, 0.54f, 0.55f, 0.55f, 0.54f, 0.53f, 0.52f, 0.52f, 0.51f, 0.5f, 0.51f, 0.52f, 0.53f, 0.54f, 0.53f},
    {0.53f, 0.54f, 0.55f, 0.56f, 0.55f, 0.54f, 0.55f, 0.56f, 0.55f, 0.54f, 0.52f, 0.52f, 0.51f, 0.52f, 0.53f, 0.54f, 0.55f, 0.56f, 0.55f},
    {0.53f, 0.54f, 0.55f, 0.56f, 0.55f, 0.54f, 0.55f, 0.56f, 0.55f, 0.54f, 0.52f, 0.52f, 0.51f, 0.52f, 0.53f, 0.54f, 0.55f, 0.56f, 0.55f},
    {0.53f, 0.54f, 0.55f, 0.56f, 0.55f, 0.54f, 0.55f, 0.56f, 0.55f, 0.54f, 0.52f, 0.52f, 0.51f, 0.52f, 0.53f, 0.53f, 0.55f, 0.57f, 0.55f},
    {0.53f, 0.55f, 0.55f, 0.56f, 0.55f, 0.54f, 0.55f, 0.56f, 0.55f, 0.54f, 0.52f, 0.52f, 0.51f, 0.52f, 0.53f, 0.52f, 0.55f, 0.56f, 0.55f},
    {0.53f, 0.52f, 0.56f, 0.57f, 0.58f, 0.59f, 0.59f, 0.57f, 0.56f, 0.54f, 0.55f, 0.55f, 0.54f, 0.53f, 0.54f, 0.55f, 0.56f, 0.58f, 0.55f},
    {0.53f, 0.52f, 0.56f, 0.57f, 0.58f, 0.59f, 0.59f, 0.57f, 0.56f, 0.54f, 0.55f, 0.55f, 0.54f, 0.53f, 0.54f, 0.55f, 0.56f, 0.58f, 0.55f},
    {0.53f, 0.52f, 0.56f, 0.57f, 0.58f, 0.59f, 0.59f, 0.57f, 0.56f, 0.54f, 0.55f, 0.55f, 0.54f, 0.53f, 0.54f, 0.55f, 0.56f, 0.58f, 0.55f},
    {0.53f, 0.52f, 0.56f, 0.57f, 0.58f, 0.59f, 0.59f, 0.57f, 0.56f, 0.54f, 0.55f, 0.55f, 0.54f, 0.53f, 0.54f, 0.55f, 0.56f, 0.58f, 0.55f},
    {0.53f, 0.52f, 0.56f, 0.57f, 0.58f, 0.59f, 0.59f, 0.57f, 0.56f, 0.54f, 0.55f, 0.55f, 0.54f, 0.53f, 0.54f, 0.55f, 0.56f, 0.58f, 0.55f},
    {0.53f, 0.52f, 0.54f, 0.56f, 0.57f, 0.58f, 0.58f, 0.56f, 0.55f, 0.54f, 0.54f, 0.53f, 0.52f, 0.52f, 0.53f, 0.54f, 0.55f, 0.56f, 0.55f},
    {0.53f, 0.52f, 0.54f, 0.56f, 0.57f, 0.57f, 0.56f, 0.56f, 0.55f, 0.54f, 0.54f, 0.53f, 0.52f, 0.52f, 0.53f, 0.54f, 0.55f, 0.56f, 0.55f},
    {0.53f, 0.53f, 0.54f, 0.55f, 0.54f, 0.54f, 0.53f, 0.52f, 0.51f, 0.52f, 0.51f, 0.51f, 0.51f, 0.52f, 0.51f, 0.53f, 0.53f, 0.53f, 0.52f},
    {0.53f, 0.52f, 0.53f, 0.54f, 0.53f, 0.53f, 0.54f, 0.55f, 0.54f, 0.53f, 0.52f, 0.52f, 0.51f, 0.52f, 0.53f, 0.52f, 0.53f, 0.54f, 0.52f},
    {0.53f, 0.52f, 0.52f, 0.53f, 0.52f, 0.52f, 0.54f, 0.55f, 0.54f, 0.53f, 0.52f, 0.52f, 0.52f, 0.51f, 0.51f, 0.51f, 0.53f, 0.54f, 0.51f},
    {0.52f, 0.52f, 0.52f, 0.53f, 0.52f, 0.51f, 0.54f, 0.55f, 0.54f, 0.53f, 0.51f, 0.51f, 0.51f, 0.51f, 0.51f, 0.52f, 0.53f, 0.54f, 0.51f},
    {0.51f, 0.52f, 0.52f, 0.52f, 0.51f, 0.5f, 0.54f, 0.55f, 0.54f, 0.53f, 0.52f, 0.51f, 0.5f, 0.51f, 0.51f, 0.51f, 0.53f, 0.54f, 0.51f},
    {0.51f, 0.52f, 0.52f, 0.52f, 0.51f, 0.5f, 0.54f, 0.55f, 0.54f, 0.53f, 0.5f, 0.51f, 0.51f, 0.51f, 0.51f, 0.52f, 0.53f, 0.53f, 0.52f},
    {0.5f, 0.52f, 0.52f, 0.52f, 0.5f, 0.5f, 0.54f, 0.55f, 0.54f, 0.53f, 0.5f, 0.51f, 0.52f, 0.52f, 0.5f, 0.52f, 0.53f, 0.52f, 0.51f},
    {0.5f, 0.52f, 0.52f, 0.51f, 0.49f, 0.5f, 0.54f, 0.55f, 0.54f, 0.53f, 0.5f, 0.51f, 0.52f, 0.5f, 0.49f, 0.48f, 0.49f, 0.5f, 0.51f},
    {0.5f, 0.52f, 0.51f, 0.5f, 0.48f, 0.5f, 0.54f, 0.55f, 0.54f, 0.53f, 0.5f, 0.51f, 0.52f, 0.5f, 0.48f, 0.49f, 0.5f, 0.51f, 0.5f},
    {0.49f, 0.52f, 0.52f, 0.5f, 0.48f, 0.5f, 0.54f, 0.55f, 0.54f, 0.53f, 0.5f, 0.51f, 0.51f, 0.51f, 0.53f, 0.52f, 0.51f, 0.5f, 0.49f},
    {0.5f, 0.52f, 0.51f, 0.49f, 0.47f, 0.5f, 0.54f, 0.55f, 0.54f, 0.53f, 0.5f, 0.51f, 0.5f, 0.51f, 0.51f, 0.52f, 0.53f, 0.52f, 0.51f},
    {0.49f, 0.51f, 0.5f, 0.49f, 0.47f, 0.49f, 0.54f, 0.55f, 0.54f, 0.53f, 0.49f, 0.5f, 0.5f, 0.51f, 0.52f, 0.53f, 0.52f, 0.51f, 0.51f},
    {0.48f, 0.5f, 0.5f, 0.48f, 0.47f, 0.48f, 0.54f, 0.55f, 0.54f, 0.53f, 0.49f, 0.5f, 0.49f, 0.52f, 0.51f, 0.51f, 0.52f, 0.52f, 0.52f},
    {0.48f, 0.5f, 0.49f, 0.47f, 0.46f, 0.47f, 0.54f, 0.55f, 0.54f, 0.53f, 0.48f, 0.49f, 0.49f, 0.51f, 0.52f, 0.51f, 0.51f, 0.5f, 0.51f},
    {0.49f, 0.5f, 0.49f, 0.47f, 0.46f, 0.47f, 0.54f, 0.55f, 0.54f, 0.53f, 0.47f, 0.48f, 0.46f, 0.48f, 0.5f, 0.51f, 0.52f, 0.51f, 0.5f},
    {0.49f, 0.48f, 0.49f, 0.48f, 0.47f, 0.48f, 0.54f, 0.55f, 0.54f, 0.53f, 0.5f, 0.51f, 0.49f, 0.5f, 0.51f, 0.52f, 0.5f, 0.49f, 0.48f},
    {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};

/* 0x101aff98 + 0x9a / + 0x8e: two more words of each part type, which the debriefing's gear rating (gear.cpp,
 * 0x1011a36d / 0x1011b1a5) reads */
const int32_t g_shellPartRating[SHELL_PART_TYPES] = {
    6, 6, 0, 2, 5, 2, 2, 2, 2, 4, 0, 1, 4, 2, 2, 2,
    0, 0, 0, -1, 0, -3, -3, -3, 0, 0, 0, -1, 0, -2, -3, -3,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    800, 1200, 1200, 2000, 400, 400, 400, 800, 2000, 400, 400, 400, 400, 400, 400, 400,
    400, 400, 400, 400, 400, 400, 1200, 6000, 400, 400, 400, 400, 400, 400, 400, 400,
    400, 400, 400, 400, 400, 1200, 6000, 1200, 1200, 200, 150, 150, 800, 800, 800, 400,
    2000, 2000, 2000, 400, 800, 800, 1200, 2000, 6000, 400, 400, 400, 400, 400, 400, 400,
    400, 400, 400, 400, 400, 400, 1200, 6000, 800, 1200, 1200, 2000, 400, 400, 400, 800,
    2000, 2000, 2000, 400, 800, 1200, 2000, 800, 1200, 1200, 2000, 400, 400, 400, 800, 2000,
    2000, 2000, 400, 800, 800, 800, 800, 400, 2000, 400, 400, 400, 800, 400, 800, 1200,
    1200, 2000, 400, 400, 400, 800, 2000, 2000, 2000, 400, 800, 800, 800, 800, 400, 2000,
    800, 1200, 2000, 400, 400, 400, 400, 400, 400, 400, 1200, 1200, 400, 400, 400, 1200,
    800, 400, 800, 1200, 1200, 2000, 400, 400, 400, 800, 2000, 2000, 2000, 400, 800, 800,
    800, 800, 400, 2000, 400, 400, 400, 800, 400, 800, 1200, 1200, 2000, 400, 400, 400,
    800, 2000, 2000, 2000, 400, 800, 800, 800, 800, 400, 2000, 800, 1200, 2000, 400, 400,
    400, 400, 400, 400, 400, 1200, 1200, 400, 400, 400, 1200, 800, 400, 800, 1200, 1200,
    2000, 400, 400, 400, 800, 2000, 2000, 2000, 400, 800, 800, 800, 800, 400, 2000, 400,
    400, 400, 800, 400, 800, 1200, 1200, 2000, 400, 400, 400, 800, 2000, 2000, 2000, 400,
    800, 800, 800, 800, 400, 2000, 800, 1200, 2000, 400, 400, 400, 400, 400, 400, 400,
    1200, 1200, 400, 400, 400, 1200, 800, 400, 800, 1200, 1200, 2000, 400, 400, 400, 800,
    2000, 2000, 2000, 400, 800, 1200, 2000, 800, 1200, 1200, 2000, 400, 400, 400, 800, 2000,
    2000, 2000, 400, 800, 800, 800, 800, 400, 2000, 800, 400, 400, 400, 400, 400, 400,
    400, 1200, 1200, 400, 400, 400, 1200, 6000, 400, 400, 800, 400, 800, 1200, 1200, 2000,
    400, 400, 400, 800, 2000, 2000, 2000, 400, 800, 800, 800, 800, 400, 2000, 800, 400,
    400, 400, 400, 400, 400, 400, 1200, 1200, 400, 400, 400, 1200, 6000, 400, 400, 800,
    400, 800, 1200, 1200, 2000, 400, 400, 400, 800, 2000, 2000, 2000, 400, 800, 800, 800,
    800, 400, 2000, 800, 400, 400, 400, 400, 400, 400, 400, 1200, 1200, 400, 400, 400,
    1200, 6000, 400, 400, 800, 400,
};
const int32_t g_shellPartRatingBase[SHELL_PART_TYPES] = {
    60, 70, 75, 90, 95, 110, 120, 200, 60, 80, 75, 90, 95, 110, 120, 150,
    30, 30, 40, 50, 60, 90, 100, 200, 30, 30, 40, 70, 70, 90, 100, 270,
    8, 9, 9, 11, 12, 20, 22, 25, 8, 9, 9, 11, 12, 20, 22, 25,
    40, 50, 45, 60, 65, 100, 110, 175, 40, 50, 45, 60, 65, 95, 100, 175,
    35, 45, 40, 55, 60, 95, 105, 170, 35, 45, 40, 55, 60, 95, 105, 170,
    180, 200, 210, 400, 500, 400, 240, 400, 150, 10, 10, 20, 100, 100, 100, 100,
    120, 120, 120, 100, 100, 100, 100, 90, 10, 10, 20, 100, 100, 100, 100, 120,
    120, 120, 100, 100, 100, 100, 90, 150, 150, 50, 80, 120, 150, 250, 600, 120,
    100, 100, 160, 180, 100, 10, 200, 350, 90, 10, 10, 20, 100, 100, 100, 100,
    120, 120, 120, 100, 100, 100, 100, 90, 180, 200, 210, 400, 500, 400, 240, 400,
    100, 100, 150, 180, 100, 200, 350, 180, 200, 210, 400, 500, 400, 240, 400, 100,
    100, 150, 180, 100, 150, 250, 600, 120, 160, 180, 10, 10, 10, 20, 180, 200,
    210, 400, 500, 400, 240, 400, 100, 100, 150, 180, 100, 150, 250, 600, 120, 160,
    220, 200, 350, 100, 100, 100, 100, 120, 120, 120, 150, 150, 100, 100, 100, 100,
    10, 20, 180, 200, 210, 400, 500, 400, 240, 400, 100, 100, 150, 180, 100, 150,
    250, 600, 120, 160, 180, 10, 10, 10, 20, 180, 200, 210, 400, 500, 400, 240,
    400, 100, 100, 150, 180, 100, 150, 250, 600, 120, 160, 220, 200, 350, 100, 100,
    100, 100, 120, 120, 120, 150, 150, 100, 100, 100, 100, 10, 20, 180, 200, 210,
    400, 500, 400, 240, 400, 100, 100, 150, 180, 100, 150, 250, 600, 120, 160, 180,
    10, 10, 10, 20, 180, 200, 210, 400, 500, 400, 240, 400, 100, 100, 150, 180,
    100, 150, 250, 600, 120, 160, 220, 200, 350, 100, 100, 100, 100, 120, 120, 120,
    150, 150, 100, 100, 100, 100, 10, 20, 180, 200, 210, 400, 500, 400, 240, 400,
    100, 100, 150, 180, 100, 200, 350, 180, 200, 210, 400, 500, 400, 240, 400, 100,
    100, 150, 180, 100, 150, 250, 600, 120, 160, 220, 100, 100, 100, 100, 120, 120,
    120, 150, 150, 100, 100, 100, 100, 90, 10, 10, 10, 20, 180, 200, 210, 400,
    500, 400, 240, 400, 100, 100, 150, 180, 100, 150, 250, 600, 120, 160, 220, 100,
    100, 100, 100, 120, 120, 120, 150, 150, 100, 100, 100, 100, 90, 10, 10, 10,
    20, 180, 200, 210, 400, 500, 400, 240, 400, 100, 100, 150, 180, 100, 150, 250,
    600, 120, 160, 220, 100, 100, 100, 100, 120, 120, 120, 150, 150, 100, 100, 100,
    100, 90, 10, 10, 10, 20,
};

/* 0x101c383c: the first word of the 0x98-byte records the rating's level indexes pick (48 read here) */
const int32_t g_shellRatingLevels[SHELL_PRIORITY_LEVELS] = {
    0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, -3, 0, 0, 4, 0,
};

/* 0x101aff98 + 0x9e: a word of each part type; an engine's power, which a new engine part's word takes in its low
 * half (0x10119e00 with 0x1011a55e) */
const int32_t g_shellPartPower[SHELL_PART_TYPES] = {
    1, 1, 3, 3, 3, 4, 4, 5, 1, 1, 3, 3, 3, 4, 4, 5,
    425, 440, 450, 620, 535, 956, 1150, 4600, 360, 440, 450, 630, 630, 940, 1055, 1820,
    1, 2, 0, 1, 2, 1, 1, 1, 1, 2, 0, 1, 2, 1, 1, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
};

/* ---- the gear editor's statistics (editor_stats.cpp) ---- */

/* 0x101aff98 + 0x0a: each part type's long name (the parts list's, looked up in the text table) */
const char *const g_shellPartLongNames[SHELL_PART_TYPES] = {
    "Cheetah", /* 0 */
    "Cheetah MK2", /* 1 */
    "Hunter", /* 2 */
    "Jaguar", /* 3 */
    "Hunter XMG", /* 4 */
    "Grizzly", /* 5 */
    "Kodiak", /* 6 */
    "Mammoth", /* 7 */
    "Iguana", /* 8 */
    "Gila", /* 9 */
    "Jager", /* 10 */
    "Black Mamba", /* 11 */
    "Gold Mamba", /* 12 */
    "Spitting Cobra", /* 13 */
    "King Cobra", /* 14 */
    "Naga", /* 15 */
    "Light Scout", /* 16 */
    "Heavy Scout", /* 17 */
    "Standard", /* 18 */
    "Advanced", /* 19 */
    "Experimental", /* 20 */
    "Heavy", /* 21 */
    "Super-Heavy", /* 22 */
    "Strider", /* 23 */
    "Light Scout", /* 24 */
    "Heavy Scout", /* 25 */
    "Standard", /* 26 */
    "Advanced", /* 27 */
    "Experimental", /* 28 */
    "Heavy", /* 29 */
    "Super-Heavy", /* 30 */
    "Strider", /* 31 */
    "Cheetah", /* 32 */
    "Cheetah MK2", /* 33 */
    "Hunter", /* 34 */
    "Jaguar", /* 35 */
    "Hunter XMG", /* 36 */
    "Grizzly", /* 37 */
    "Kodiak", /* 38 */
    "Mammoth", /* 39 */
    "Iguana", /* 40 */
    "Gila", /* 41 */
    "Jager", /* 42 */
    "Black Mamba", /* 43 */
    "Gold Mamba", /* 44 */
    "Spitting Cobra", /* 45 */
    "King Cobra", /* 46 */
    "Naga", /* 47 */
    "Cheetah", /* 48 */
    "Cheetah MK2", /* 49 */
    "Hunter", /* 50 */
    "Jaguar", /* 51 */
    "Hunter XMG", /* 52 */
    "Grizzly", /* 53 */
    "Kodiak", /* 54 */
    "Mammoth", /* 55 */
    "Iguana", /* 56 */
    "Gila", /* 57 */
    "Jager", /* 58 */
    "Black Mamba", /* 59 */
    "Gold Mamba", /* 60 */
    "Spitting Cobra", /* 61 */
    "King Cobra", /* 62 */
    "Naga", /* 63 */
    "Cheetah", /* 64 */
    "Cheetah MK2", /* 65 */
    "Hunter", /* 66 */
    "Jaguar", /* 67 */
    "Hunter XMG", /* 68 */
    "Grizzly", /* 69 */
    "Kodiak", /* 70 */
    "Mammoth", /* 71 */
    "Iguana", /* 72 */
    "Gila", /* 73 */
    "Jager", /* 74 */
    "Black Mamba", /* 75 */
    "Gold Mamba", /* 76 */
    "Spitting Cobra", /* 77 */
    "King Cobra", /* 78 */
    "Naga", /* 79 */
    "Light Autocannon", /* 80 */
    "Medium Autocannon", /* 81 */
    "Heavy Autocannon", /* 82 */
    "Light Field Gun", /* 83 */
    "Snub Cannon", /* 84 */
    "Fragmentation Cannon", /* 85 */
    "Light Grenade Launcher", /* 86 */
    "Heavy Grenade Launcher", /* 87 */
    "Light Railgun", /* 88 */
    "Left Light Machine Gun", /* 89 */
    "Left Heavy Machine Gun", /* 90 */
    "Left Anti-Personnel Grenade Launcher", /* 91 */
    "Left Light Rocket Pack 8", /* 92 */
    "Left Light Rocket Pack 16", /* 93 */
    "Left Light Rocket Pack 24", /* 94 */
    "Left Light Rocket Pack 32", /* 95 */
    "Left Medium Rocket Pack 9", /* 96 */
    "Left Medium Rocket Pack 18", /* 97 */
    "Left Medium Rocket Pack 36", /* 98 */
    "Left Incendiary Rocket Pack 10", /* 99 */
    "Left Incendiary Rocket Pack 20", /* 100 */
    "Left Incendiary Rocket Pack 30", /* 101 */
    "Left Anti-Tank Missile", /* 102 */
    "Left Anti-Gear Missile", /* 103 */
    "Right Light Machine Gun", /* 104 */
    "Right Heavy Machine Gun", /* 105 */
    "Right Anti-Personnel Grenade Launcher", /* 106 */
    "Right Light Rocket Pack 8", /* 107 */
    "Right Light Rocket Pack 16", /* 108 */
    "Right Light Rocket Pack 24", /* 109 */
    "Right Light Rocket Pack 32", /* 110 */
    "Right Medium Rocket Pack 9", /* 111 */
    "Right Medium Rocket Pack 18", /* 112 */
    "Right Medium Rocket Pack 36", /* 113 */
    "Right Incendiary Rocket Pack 10", /* 114 */
    "Right Incendiary Rocket Pack 20", /* 115 */
    "Right Incendiary Rocket Pack 30", /* 116 */
    "Right Anti-Tank Missile", /* 117 */
    "Right Anti-Gear Missile", /* 118 */
    "Heavy Rocket Pack 24", /* 119 */
    "Heavy Rocket Pack 48", /* 120 */
    "Hand Grenade", /* 121 */
    "Haywire Grenade", /* 122 */
    "Heavy Grenade", /* 123 */
    "Light Bazooka", /* 124 */
    "Medium Bazooka", /* 125 */
    "Heavy Bazooka", /* 126 */
    "Rapid-Fire Bazooka", /* 127 */
    "Sniper Laser Cannon", /* 128 */
    "Light Laser Cannon", /* 129 */
    "Heavy Laser Cannon", /* 130 */
    "Light Particle Accelerator", /* 131 */
    "Gatling Laser Cannon", /* 132 */
    "Anti-Personnel Mortar", /* 133 */
    "Light Guided Mortar", /* 134 */
    "Heavy Guided Mortar", /* 135 */
    "Engine-Mounted Anti-Gear Missile", /* 136 */
    "Light Machine Gun", /* 137 */
    "Heavy Machine Gun", /* 138 */
    "Anti-Personnel Grenade Launcher", /* 139 */
    "Light Rocket Pack 8", /* 140 */
    "Light Rocket Pack 16", /* 141 */
    "Light Rocket Pack 24", /* 142 */
    "Light Rocket Pack 32", /* 143 */
    "Medium Rocket Pack 9", /* 144 */
    "Medium Rocket Pack 18", /* 145 */
    "Medium Rocket Pack 36", /* 146 */
    "Incendiary Rocket Pack 10", /* 147 */
    "Incendiary Rocket Pack 20", /* 148 */
    "Incendiary Rocket Pack 30", /* 149 */
    "Anti-Tank Missile", /* 150 */
    "Anti-Gear Missile", /* 151 */
    "Head Light Autocannon", /* 152 */
    "Head Medium Autocannon", /* 153 */
    "Head Heavy Autocannon", /* 154 */
    "Head Light Field Gun", /* 155 */
    "Head Snub Cannon", /* 156 */
    "Head Fragmentation Cannon", /* 157 */
    "Head Light Grenade Launcher", /* 158 */
    "Head Heavy Grenade Launcher", /* 159 */
    "Head Sniper Laser Cannon", /* 160 */
    "Head Light Laser Cannon", /* 161 */
    "Head Light Railgun", /* 162 */
    "Head Light Particle Accelerator", /* 163 */
    "Head Gatling Laser Cannon", /* 164 */
    "Head Light Guided Mortar", /* 165 */
    "Head Heavy Guided Mortar", /* 166 */
    "Left Torso Light Autocannon", /* 167 */
    "Left Torso Medium Autocannon", /* 168 */
    "Left Torso Heavy Autocannon", /* 169 */
    "Left Torso Light Field Gun", /* 170 */
    "Left Torso Snub Cannon", /* 171 */
    "Left Torso Fragmentation Cannon", /* 172 */
    "Left Torso Light Grenade Launcher", /* 173 */
    "Left Torso Heavy Grenade Launcher", /* 174 */
    "Left Torso Sniper Laser Cannon", /* 175 */
    "Left Torso Light Laser Cannon", /* 176 */
    "Left Torso Light Railgun", /* 177 */
    "Left Torso Light Particle Accelerator", /* 178 */
    "Left Torso Gatling Laser Cannon", /* 179 */
    "Left Torso Light Bazooka", /* 180 */
    "Left Torso Medium Bazooka", /* 181 */
    "Left Torso Heavy Bazooka", /* 182 */
    "Left Torso Rapid-Fire Bazooka", /* 183 */
    "Left Torso Heavy Laser Cannon", /* 184 */
    "Left Torso Heavy Particle Accelerator", /* 185 */
    "Left Torso Light Machine Gun", /* 186 */
    "Left Torso Heavy Machine Gun", /* 187 */
    "Left Torso Anti-Personnel Mortar", /* 188 */
    "Left Torso Anti-Personnel Grenade Launcher", /* 189 */
    "Left Arm Light Autocannon", /* 190 */
    "Left Arm Medium Autocannon", /* 191 */
    "Left Arm Heavy Autocannon", /* 192 */
    "Left Arm Light Field Gun", /* 193 */
    "Left Arm Snub Cannon", /* 194 */
    "Left Arm Fragmentation Cannon", /* 195 */
    "Left Arm Light Grenade Launcher", /* 196 */
    "Left Arm Heavy Grenade Launcher", /* 197 */
    "Left Arm Sniper Laser Cannon", /* 198 */
    "Left Arm Light Laser Cannon", /* 199 */
    "Left Arm Light Railgun", /* 200 */
    "Left Arm Light Particle Accelerator", /* 201 */
    "Left Arm Gatling Laser Cannon", /* 202 */
    "Left Arm Light Bazooka", /* 203 */
    "Left Arm Medium Bazooka", /* 204 */
    "Left Arm Heavy Bazooka", /* 205 */
    "Left Arm Rapid-Fire Bazooka", /* 206 */
    "Left Arm Heavy Laser Cannon", /* 207 */
    "Left Arm Heavy Particle Accelerator", /* 208 */
    "Left Arm Light Guided Mortar", /* 209 */
    "Left Arm Heavy Guided Mortar", /* 210 */
    "Left Arm Light Rocket Pack 8", /* 211 */
    "Left Arm Light Rocket Pack 16", /* 212 */
    "Left Arm Light Rocket Pack 24", /* 213 */
    "Left Arm Light Rocket Pack 32", /* 214 */
    "Left Arm Medium Rocket Pack 9", /* 215 */
    "Left Arm Medium Rocket Pack 18", /* 216 */
    "Left Arm Medium Rocket Pack 36", /* 217 */
    "Left Arm Heavy Rocket Pack 24", /* 218 */
    "Left Arm Heavy Rocket Pack 48", /* 219 */
    "Left Arm Incendiary Rocket Pack 10", /* 220 */
    "Left Arm Incendiary Rocket Pack 20", /* 221 */
    "Left Arm Incendiary Rocket Pack 30", /* 222 */
    "Left Arm Anti-Tank Missile", /* 223 */
    "Left Arm Anti-Personnel Mortar", /* 224 */
    "Left Arm Anti-Personnel Grenade Launcher", /* 225 */
    "Right Torso Light Autocannon", /* 226 */
    "Right Torso Medium Autocannon", /* 227 */
    "Right Torso Heavy Autocannon", /* 228 */
    "Right Torso Light Field Gun", /* 229 */
    "Right Torso Snub Cannon", /* 230 */
    "Right Torso Fragmentation Cannon", /* 231 */
    "Right Torso Light Grenade Launcher", /* 232 */
    "Right Torso Heavy Grenade Launcher", /* 233 */
    "Right Torso Sniper Laser Cannon", /* 234 */
    "Right Torso Light Laser Cannon", /* 235 */
    "Right Torso Light Railgun", /* 236 */
    "Right Torso Light Particle Accelerator", /* 237 */
    "Right Torso Gatling Laser Cannon", /* 238 */
    "Right Torso Light Bazooka", /* 239 */
    "Right Torso Medium Bazooka", /* 240 */
    "Right Torso Heavy Bazooka", /* 241 */
    "Right Torso Rapid-Fire Bazooka", /* 242 */
    "Right Torso Heavy Laser Cannon", /* 243 */
    "Right Torso Heavy Particle Accelerator", /* 244 */
    "Right Torso Light Machine Gun", /* 245 */
    "Right Torso Heavy Machine Gun", /* 246 */
    "Right Torso Anti-Personnel Mortar", /* 247 */
    "Right Torso Anti-Personnel Grenade Launcher", /* 248 */
    "Right Arm Light Autocannon", /* 249 */
    "Right Arm Medium Autocannon", /* 250 */
    "Right Arm Heavy Autocannon", /* 251 */
    "Right Arm Light Field Gun", /* 252 */
    "Right Arm Snub Cannon", /* 253 */
    "Right Arm Fragmentation Cannon", /* 254 */
    "Right Arm Light Grenade Launcher", /* 255 */
    "Right Arm Heavy Grenade Launcher", /* 256 */
    "Right Arm Sniper Laser Cannon", /* 257 */
    "Right Arm Light Laser Cannon", /* 258 */
    "Right Arm Light Railgun", /* 259 */
    "Right Arm Light Particle Accelerator", /* 260 */
    "Right Arm Gatling Laser Cannon", /* 261 */
    "Right Arm Light Bazooka", /* 262 */
    "Right Arm Medium Bazooka", /* 263 */
    "Right Arm Heavy Bazooka", /* 264 */
    "Right Arm Rapid-Fire Bazooka", /* 265 */
    "Right Arm Heavy Laser Cannon", /* 266 */
    "Right Arm Heavy Particle Accelerator", /* 267 */
    "Right Arm Light Guided Mortar", /* 268 */
    "Right Arm Heavy Guided Mortar", /* 269 */
    "Right Arm Light Rocket Pack 8", /* 270 */
    "Right Arm Light Rocket Pack 16", /* 271 */
    "Right Arm Light Rocket Pack 24", /* 272 */
    "Right Arm Light Rocket Pack 32", /* 273 */
    "Right Arm Medium Rocket Pack 9", /* 274 */
    "Right Arm Medium Rocket Pack 18", /* 275 */
    "Right Arm Medium Rocket Pack 36", /* 276 */
    "Right Arm Heavy Rocket Pack 24", /* 277 */
    "Right Arm Heavy Rocket Pack 48", /* 278 */
    "Right Arm Incendiary Rocket Pack 10", /* 279 */
    "Right Arm Incendiary Rocket Pack 20", /* 280 */
    "Right Arm Incendiary Rocket Pack 30", /* 281 */
    "Right Arm Anti-Tank Missile", /* 282 */
    "Right Arm Anti-Personnel Mortar", /* 283 */
    "Right Arm Anti-Personnel Grenade Launcher", /* 284 */
    "Torso Light Autocannon", /* 285 */
    "Torso Medium Autocannon", /* 286 */
    "Torso Heavy Autocannon", /* 287 */
    "Torso Light Field Gun", /* 288 */
    "Torso Snub Cannon", /* 289 */
    "Torso Fragmentation Cannon", /* 290 */
    "Torso Light Grenade Launcher", /* 291 */
    "Torso Heavy Grenade Launcher", /* 292 */
    "Torso Sniper Laser Cannon", /* 293 */
    "Torso Light Laser Cannon", /* 294 */
    "Torso Light Railgun", /* 295 */
    "Torso Light Particle Accelerator", /* 296 */
    "Torso Gatling Laser Cannon", /* 297 */
    "Torso Light Bazooka", /* 298 */
    "Torso Medium Bazooka", /* 299 */
    "Torso Heavy Bazooka", /* 300 */
    "Torso Rapid-Fire Bazooka", /* 301 */
    "Torso Heavy Laser Cannon", /* 302 */
    "Torso Heavy Particle Accelerator", /* 303 */
    "Torso Light Machine Gun", /* 304 */
    "Torso Heavy Machine Gun", /* 305 */
    "Torso Anti-Personnel Mortar", /* 306 */
    "Torso Anti-Personnel Grenade Launcher", /* 307 */
    "Arm Light Autocannon", /* 308 */
    "Arm Medium Autocannon", /* 309 */
    "Arm Heavy Autocannon", /* 310 */
    "Arm Light Field Gun", /* 311 */
    "Arm Snub Cannon", /* 312 */
    "Arm Fragmentation Cannon", /* 313 */
    "Arm Light Grenade Launcher", /* 314 */
    "Arm Heavy Grenade Launcher", /* 315 */
    "Arm Sniper Laser Cannon", /* 316 */
    "Arm Light Laser Cannon", /* 317 */
    "Arm Light Railgun", /* 318 */
    "Arm Light Particle Accelerator", /* 319 */
    "Arm Gatling Laser Cannon", /* 320 */
    "Arm Light Bazooka", /* 321 */
    "Arm Medium Bazooka", /* 322 */
    "Arm Heavy Bazooka", /* 323 */
    "Arm Rapid-Fire Bazooka", /* 324 */
    "Arm Heavy Laser Cannon", /* 325 */
    "Arm Heavy Particle Accelerator", /* 326 */
    "Arm Light Guided Mortar", /* 327 */
    "Arm Heavy Guided Mortar", /* 328 */
    "Arm Light Rocket Pack 8", /* 329 */
    "Arm Light Rocket Pack 16", /* 330 */
    "Arm Light Rocket Pack 24", /* 331 */
    "Arm Light Rocket Pack 32", /* 332 */
    "Arm Medium Rocket Pack 9", /* 333 */
    "Arm Medium Rocket Pack 18", /* 334 */
    "Arm Medium Rocket Pack 36", /* 335 */
    "Arm Heavy Rocket Pack 24", /* 336 */
    "Arm Heavy Rocket Pack 48", /* 337 */
    "Arm Incendiary Rocket Pack 10", /* 338 */
    "Arm Incendiary Rocket Pack 20", /* 339 */
    "Arm Incendiary Rocket Pack 30", /* 340 */
    "Arm Anti-Tank Missile", /* 341 */
    "Arm Anti-Personnel Mortar", /* 342 */
    "Arm Anti-Personnel Grenade Launcher", /* 343 */
    "Nose Light Autocannon", /* 344 */
    "Nose Medium Autocannon", /* 345 */
    "Nose Heavy Autocannon", /* 346 */
    "Nose Light Field Gun", /* 347 */
    "Nose Snub Cannon", /* 348 */
    "Nose Fragmentation Cannon", /* 349 */
    "Nose Light Grenade Launcher", /* 350 */
    "Nose Heavy Grenade Launcher", /* 351 */
    "Nose Sniper Laser Cannon", /* 352 */
    "Nose Light Laser Cannon", /* 353 */
    "Nose Light Railgun", /* 354 */
    "Nose Light Particle Accelerator", /* 355 */
    "Nose Gatling Laser Cannon", /* 356 */
    "Nose Light Guided Mortar", /* 357 */
    "Nose Heavy Guided Mortar", /* 358 */
    "Left Shoulder Light Autocannon", /* 359 */
    "Left Shoulder Medium Autocannon", /* 360 */
    "Left Shoulder Heavy Autocannon", /* 361 */
    "Left Shoulder Light Field Gun", /* 362 */
    "Left Shoulder Snub Cannon", /* 363 */
    "Left Shoulder Fragmentation Cannon", /* 364 */
    "Left Shoulder Light Grenade Launcher", /* 365 */
    "Left Shoulder Heavy Grenade Launcher", /* 366 */
    "Left Shoulder Sniper Laser Cannon", /* 367 */
    "Left Shoulder Light Laser Cannon", /* 368 */
    "Left Shoulder Light Railgun", /* 369 */
    "Left Shoulder Light Particle Accelerator", /* 370 */
    "Left Shoulder Gatling Laser Cannon", /* 371 */
    "Left Shoulder Light Bazooka", /* 372 */
    "Left Shoulder Medium Bazooka", /* 373 */
    "Left Shoulder Heavy Bazooka", /* 374 */
    "Left Shoulder Rapid-Fire Bazooka", /* 375 */
    "Left Shoulder Heavy Laser Cannon", /* 376 */
    "Left Shoulder Heavy Particle Accelerator", /* 377 */
    "Left Shoulder Light Rocket Pack 8", /* 378 */
    "Left Shoulder Light Rocket Pack 16", /* 379 */
    "Left Shoulder Light Rocket Pack 24", /* 380 */
    "Left Shoulder Light Rocket Pack 32", /* 381 */
    "Left Shoulder Medium Rocket Pack 9", /* 382 */
    "Left Shoulder Medium Rocket Pack 18", /* 383 */
    "Left Shoulder Medium Rocket Pack 36", /* 384 */
    "Left Shoulder Heavy Rocket Pack 24", /* 385 */
    "Left Shoulder Heavy Rocket Pack 48", /* 386 */
    "Left Shoulder Incendiary Rocket Pack 10", /* 387 */
    "Left Shoulder Incendiary Rocket Pack 20", /* 388 */
    "Left Shoulder Incendiary Rocket Pack 30", /* 389 */
    "Left Shoulder Anti-Tank Missile", /* 390 */
    "Left Shoulder Anti-Gear Missile", /* 391 */
    "Left Shoulder Light Machine Gun", /* 392 */
    "Left Shoulder Heavy Machine Gun", /* 393 */
    "Left Shoulder Anti-Personnel Mortar", /* 394 */
    "Left Shoulder Anti-Personnel Grenade Launcher", /* 395 */
    "Right Shoulder Light Autocannon", /* 396 */
    "Right Shoulder Medium Autocannon", /* 397 */
    "Right Shoulder Heavy Autocannon", /* 398 */
    "Right Shoulder Light Field Gun", /* 399 */
    "Right Shoulder Snub Cannon", /* 400 */
    "Right Shoulder Fragmentation Cannon", /* 401 */
    "Right Shoulder Light Grenade Launcher", /* 402 */
    "Right Shoulder Heavy Grenade Launcher", /* 403 */
    "Right Shoulder Sniper Laser Cannon", /* 404 */
    "Right Shoulder Light Laser Cannon", /* 405 */
    "Right Shoulder Light Railgun", /* 406 */
    "Right Shoulder Light Particle Accelerator", /* 407 */
    "Right Shoulder Gatling Laser Cannon", /* 408 */
    "Right Shoulder Light Bazooka", /* 409 */
    "Right Shoulder Medium Bazooka", /* 410 */
    "Right Shoulder Heavy Bazooka", /* 411 */
    "Right Shoulder Rapid-Fire Bazooka", /* 412 */
    "Right Shoulder Heavy Laser Cannon", /* 413 */
    "Right Shoulder Heavy Particle Accelerator", /* 414 */
    "Right Shoulder Light Rocket Pack 8", /* 415 */
    "Right Shoulder Light Rocket Pack 16", /* 416 */
    "Right Shoulder Light Rocket Pack 24", /* 417 */
    "Right Shoulder Light Rocket Pack 32", /* 418 */
    "Right Shoulder Medium Rocket Pack 9", /* 419 */
    "Right Shoulder Medium Rocket Pack 18", /* 420 */
    "Right Shoulder Medium Rocket Pack 36", /* 421 */
    "Right Shoulder Heavy Rocket Pack 24", /* 422 */
    "Right Shoulder Heavy Rocket Pack 48", /* 423 */
    "Right Shoulder Incendiary Rocket Pack 10", /* 424 */
    "Right Shoulder Incendiary Rocket Pack 20", /* 425 */
    "Right Shoulder Incendiary Rocket Pack 30", /* 426 */
    "Right Shoulder Anti-Tank Missile", /* 427 */
    "Right Shoulder Anti-Gear Missile", /* 428 */
    "Right Shoulder Light Machine Gun", /* 429 */
    "Right Shoulder Heavy Machine Gun", /* 430 */
    "Right Shoulder Anti-Personnel Mortar", /* 431 */
    "Right Shoulder Anti-Personnel Grenade Launcher", /* 432 */
    "Shoulder Light Autocannon", /* 433 */
    "Shoulder Medium Autocannon", /* 434 */
    "Shoulder Heavy Autocannon", /* 435 */
    "Shoulder Light Field Gun", /* 436 */
    "Shoulder Snub Cannon", /* 437 */
    "Shoulder Fragmentation Cannon", /* 438 */
    "Shoulder Light Grenade Launcher", /* 439 */
    "Shoulder Heavy Grenade Launcher", /* 440 */
    "Shoulder Sniper Laser Cannon", /* 441 */
    "Shoulder Light Laser Cannon", /* 442 */
    "Shoulder Light Railgun", /* 443 */
    "Shoulder Light Particle Accelerator", /* 444 */
    "Shoulder Gatling Laser Cannon", /* 445 */
    "Shoulder Light Bazooka", /* 446 */
    "Shoulder Medium Bazooka", /* 447 */
    "Shoulder Heavy Bazooka", /* 448 */
    "Shoulder Rapid-Fire Bazooka", /* 449 */
    "Shoulder Heavy Laser Cannon", /* 450 */
    "Shoulder Heavy Particle Accelerator", /* 451 */
    "Shoulder Light Rocket Pack 8", /* 452 */
    "Shoulder Light Rocket Pack 16", /* 453 */
    "Shoulder Light Rocket Pack 24", /* 454 */
    "Shoulder Light Rocket Pack 32", /* 455 */
    "Shoulder Medium Rocket Pack 9", /* 456 */
    "Shoulder Medium Rocket Pack 18", /* 457 */
    "Shoulder Medium Rocket Pack 36", /* 458 */
    "Shoulder Heavy Rocket Pack 24", /* 459 */
    "Shoulder Heavy Rocket Pack 48", /* 460 */
    "Shoulder Incendiary Rocket Pack 10", /* 461 */
    "Shoulder Incendiary Rocket Pack 20", /* 462 */
    "Shoulder Incendiary Rocket Pack 30", /* 463 */
    "Shoulder Anti-Tank Missile", /* 464 */
    "Shoulder Anti-Gear Missile", /* 465 */
    "Shoulder Light Machine Gun", /* 466 */
    "Shoulder Heavy Machine Gun", /* 467 */
    "Shoulder Anti-Personnel Mortar", /* 468 */
    "Shoulder Anti-Personnel Grenade Launcher", /* 469 */
};

/* 0x101aff98 + 0x64 (0x101afffc): nonzero when the parts list offers the part type */
const int32_t g_shellPartListed[SHELL_PART_TYPES] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0,
    1, 1, 1, 1, 1, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 1,
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0,
    0, 0, 0, 0, 0, 1, 1, 0, 1, 1, 0, 0, 0, 1, 1, 1,
    0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0,
    1, 1, 0, 1, 1, 0, 0, 0, 1, 1, 1, 0, 0, 1, 0, 0,
    0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 1,
    0, 0, 0, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0,
    1, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 0, 1,
    1, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1,
    1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0,
    0, 1, 1, 0, 1, 1, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0,
    0, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 0, 0, 0, 0, 1, 1, 0, 1, 1, 0, 0, 0, 1, 1,
    1, 1, 0, 0, 0, 0,
};

/* 0x101aff98 + 0x7a, + 0x7e, + 0x82 (0x101b0012 ..): the part type's model place x, y, z (float words) */
const uint32_t g_shellPartPlace[SHELL_PART_TYPES][3] = {
    {0x00000000, 0x00000000, 0x435c0000}, /* 0 */
    {0x00000000, 0x00000000, 0x435c0000}, /* 1 */
    {0x00000000, 0x00000000, 0x435c0000}, /* 2 */
    {0x00000000, 0x00000000, 0x435c0000}, /* 3 */
    {0x00000000, 0x00000000, 0x435c0000}, /* 4 */
    {0x00000000, 0x00000000, 0x435c0000}, /* 5 */
    {0x00000000, 0x00000000, 0x435c0000}, /* 6 */
    {0x00000000, 0x00000000, 0x442f0000}, /* 7 */
    {0x00000000, 0x00000000, 0x435c0000}, /* 8 */
    {0x00000000, 0x00000000, 0x435c0000}, /* 9 */
    {0x00000000, 0x00000000, 0x435c0000}, /* 10 */
    {0x00000000, 0x00000000, 0x435c0000}, /* 11 */
    {0x00000000, 0x00000000, 0x435c0000}, /* 12 */
    {0x00000000, 0x00000000, 0x435c0000}, /* 13 */
    {0x00000000, 0x00000000, 0x435c0000}, /* 14 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 15 */
    {0x00000000, 0x00000000, 0x437a0000}, /* 16 */
    {0x00000000, 0x00000000, 0x437a0000}, /* 17 */
    {0x00000000, 0x00000000, 0x437a0000}, /* 18 */
    {0x00000000, 0x00000000, 0x437a0000}, /* 19 */
    {0x00000000, 0x00000000, 0x437a0000}, /* 20 */
    {0x00000000, 0x00000000, 0x437a0000}, /* 21 */
    {0x00000000, 0x00000000, 0x437a0000}, /* 22 */
    {0x00000000, 0x00000000, 0x437a0000}, /* 23 */
    {0x00000000, 0x00000000, 0x437a0000}, /* 24 */
    {0x00000000, 0x00000000, 0x437a0000}, /* 25 */
    {0x00000000, 0x00000000, 0x437a0000}, /* 26 */
    {0x00000000, 0x00000000, 0x437a0000}, /* 27 */
    {0x00000000, 0x00000000, 0x437a0000}, /* 28 */
    {0x00000000, 0x00000000, 0x437a0000}, /* 29 */
    {0x00000000, 0x00000000, 0x437a0000}, /* 30 */
    {0x00000000, 0x00000000, 0x437a0000}, /* 31 */
    {0x00000000, 0x00000000, 0x43160000}, /* 32 */
    {0x00000000, 0x00000000, 0x43160000}, /* 33 */
    {0x00000000, 0x00000000, 0x43160000}, /* 34 */
    {0x00000000, 0x00000000, 0x43160000}, /* 35 */
    {0x00000000, 0x00000000, 0x43160000}, /* 36 */
    {0x00000000, 0x00000000, 0x43160000}, /* 37 */
    {0x00000000, 0x00000000, 0x43160000}, /* 38 */
    {0x00000000, 0x00000000, 0x43160000}, /* 39 */
    {0x00000000, 0x00000000, 0x43160000}, /* 40 */
    {0x00000000, 0x00000000, 0x43160000}, /* 41 */
    {0x00000000, 0x00000000, 0x43160000}, /* 42 */
    {0x00000000, 0x00000000, 0x43160000}, /* 43 */
    {0x00000000, 0x00000000, 0x43160000}, /* 44 */
    {0x00000000, 0x00000000, 0x43160000}, /* 45 */
    {0x00000000, 0x00000000, 0x43160000}, /* 46 */
    {0x00000000, 0x00000000, 0x43160000}, /* 47 */
    {0x00000000, 0x42c80000, 0x437a0000}, /* 48 */
    {0x00000000, 0x42c80000, 0x437a0000}, /* 49 */
    {0x00000000, 0x42c80000, 0x437a0000}, /* 50 */
    {0x00000000, 0x42c80000, 0x437a0000}, /* 51 */
    {0x00000000, 0x42c80000, 0x437a0000}, /* 52 */
    {0x00000000, 0x42c80000, 0x437a0000}, /* 53 */
    {0x00000000, 0x42c80000, 0x437a0000}, /* 54 */
    {0x00000000, 0x42c80000, 0x437a0000}, /* 55 */
    {0x00000000, 0x42c80000, 0x437a0000}, /* 56 */
    {0x00000000, 0x42c80000, 0x437a0000}, /* 57 */
    {0x00000000, 0x42c80000, 0x437a0000}, /* 58 */
    {0x00000000, 0x42c80000, 0x437a0000}, /* 59 */
    {0x00000000, 0x42c80000, 0x437a0000}, /* 60 */
    {0x00000000, 0x42c80000, 0x437a0000}, /* 61 */
    {0x00000000, 0x42c80000, 0x437a0000}, /* 62 */
    {0x00000000, 0x42c80000, 0x437a0000}, /* 63 */
    {0x00000000, 0x43480000, 0x43960000}, /* 64 */
    {0x00000000, 0x43480000, 0x43960000}, /* 65 */
    {0x00000000, 0x43480000, 0x43960000}, /* 66 */
    {0x00000000, 0x43480000, 0x43960000}, /* 67 */
    {0x00000000, 0x43480000, 0x43960000}, /* 68 */
    {0x00000000, 0x43480000, 0x43960000}, /* 69 */
    {0x00000000, 0x43480000, 0x43960000}, /* 70 */
    {0x00000000, 0x43480000, 0x43960000}, /* 71 */
    {0x00000000, 0x43480000, 0x43960000}, /* 72 */
    {0x00000000, 0x43480000, 0x43960000}, /* 73 */
    {0x00000000, 0x43480000, 0x43960000}, /* 74 */
    {0x00000000, 0x43480000, 0x43960000}, /* 75 */
    {0x00000000, 0x43480000, 0x43960000}, /* 76 */
    {0x00000000, 0x43480000, 0x43960000}, /* 77 */
    {0x00000000, 0x43480000, 0x43960000}, /* 78 */
    {0x00000000, 0x43480000, 0x43960000}, /* 79 */
    {0x00000000, 0x42c80000, 0x43480000}, /* 80 */
    {0x00000000, 0x42c80000, 0x43480000}, /* 81 */
    {0x00000000, 0x42c80000, 0x43480000}, /* 82 */
    {0x00000000, 0x42c80000, 0x43480000}, /* 83 */
    {0x00000000, 0x428c0000, 0x43480000}, /* 84 */
    {0x00000000, 0x43020000, 0x43480000}, /* 85 */
    {0x00000000, 0x42c80000, 0x43480000}, /* 86 */
    {0x00000000, 0x42c80000, 0x43480000}, /* 87 */
    {0x00000000, 0x00000000, 0x43480000}, /* 88 */
    {0x00000000, 0x00000000, 0x42c80000}, /* 89 */
    {0x00000000, 0x00000000, 0x42c80000}, /* 90 */
    {0x00000000, 0x00000000, 0x42c80000}, /* 91 */
    {0x00000000, 0x00000000, 0x43480000}, /* 92 */
    {0x00000000, 0x00000000, 0x43480000}, /* 93 */
    {0x00000000, 0x00000000, 0x43480000}, /* 94 */
    {0x00000000, 0x00000000, 0x43480000}, /* 95 */
    {0x00000000, 0x00000000, 0x43480000}, /* 96 */
    {0x00000000, 0x00000000, 0x43480000}, /* 97 */
    {0x00000000, 0x00000000, 0x43480000}, /* 98 */
    {0x00000000, 0x00000000, 0x43480000}, /* 99 */
    {0x00000000, 0x00000000, 0x43480000}, /* 100 */
    {0x00000000, 0x00000000, 0x43480000}, /* 101 */
    {0x00000000, 0x00000000, 0x43480000}, /* 102 */
    {0x00000000, 0x00000000, 0x43480000}, /* 103 */
    {0x00000000, 0x00000000, 0x42c80000}, /* 104 */
    {0x00000000, 0x00000000, 0x42c80000}, /* 105 */
    {0x00000000, 0x00000000, 0x42c80000}, /* 106 */
    {0x00000000, 0x00000000, 0x43480000}, /* 107 */
    {0x00000000, 0x00000000, 0x43480000}, /* 108 */
    {0x00000000, 0x00000000, 0x43480000}, /* 109 */
    {0x00000000, 0x00000000, 0x43480000}, /* 110 */
    {0x00000000, 0x00000000, 0x43480000}, /* 111 */
    {0x00000000, 0x00000000, 0x43480000}, /* 112 */
    {0x00000000, 0x00000000, 0x43480000}, /* 113 */
    {0x00000000, 0x00000000, 0x43480000}, /* 114 */
    {0x00000000, 0x00000000, 0x43480000}, /* 115 */
    {0x00000000, 0x00000000, 0x43480000}, /* 116 */
    {0x00000000, 0x00000000, 0x43480000}, /* 117 */
    {0x00000000, 0x00000000, 0x43480000}, /* 118 */
    {0x00000000, 0x00000000, 0x43960000}, /* 119 */
    {0x00000000, 0x00000000, 0x43960000}, /* 120 */
    {0x00000000, 0x00000000, 0x42c80000}, /* 121 */
    {0x00000000, 0x00000000, 0x42c80000}, /* 122 */
    {0x00000000, 0x00000000, 0x42c80000}, /* 123 */
    {0x00000000, 0xc2480000, 0x43480000}, /* 124 */
    {0x00000000, 0xc2480000, 0x43480000}, /* 125 */
    {0x00000000, 0xc3160000, 0x43480000}, /* 126 */
    {0x00000000, 0xc2480000, 0x43480000}, /* 127 */
    {0x00000000, 0x42a00000, 0x43480000}, /* 128 */
    {0x00000000, 0x43480000, 0x43480000}, /* 129 */
    {0x00000000, 0x00000000, 0x43480000}, /* 130 */
    {0x00000000, 0x42200000, 0x43480000}, /* 131 */
    {0x00000000, 0x43160000, 0x43480000}, /* 132 */
    {0x00000000, 0x00000000, 0x43480000}, /* 133 */
    {0x00000000, 0x00000000, 0x43480000}, /* 134 */
    {0x00000000, 0x00000000, 0x43480000}, /* 135 */
    {0x00000000, 0x00000000, 0x437a0000}, /* 136 */
    {0x00000000, 0x00000000, 0x42c80000}, /* 137 */
    {0x00000000, 0x00000000, 0x42c80000}, /* 138 */
    {0x00000000, 0x00000000, 0x42960000}, /* 139 */
    {0x00000000, 0x00000000, 0x43480000}, /* 140 */
    {0x00000000, 0x00000000, 0x43480000}, /* 141 */
    {0x00000000, 0x00000000, 0x43480000}, /* 142 */
    {0x00000000, 0x00000000, 0x43480000}, /* 143 */
    {0x00000000, 0x00000000, 0x43480000}, /* 144 */
    {0x00000000, 0x00000000, 0x43480000}, /* 145 */
    {0x00000000, 0x00000000, 0x43480000}, /* 146 */
    {0x00000000, 0x00000000, 0x43480000}, /* 147 */
    {0x00000000, 0x00000000, 0x43480000}, /* 148 */
    {0x00000000, 0x00000000, 0x43480000}, /* 149 */
    {0x00000000, 0x00000000, 0x43160000}, /* 150 */
    {0x00000000, 0x00000000, 0x43160000}, /* 151 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 152 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 153 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 154 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 155 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 156 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 157 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 158 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 159 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 160 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 161 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 162 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 163 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 164 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 165 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 166 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 167 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 168 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 169 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 170 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 171 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 172 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 173 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 174 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 175 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 176 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 177 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 178 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 179 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 180 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 181 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 182 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 183 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 184 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 185 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 186 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 187 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 188 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 189 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 190 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 191 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 192 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 193 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 194 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 195 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 196 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 197 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 198 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 199 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 200 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 201 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 202 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 203 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 204 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 205 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 206 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 207 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 208 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 209 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 210 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 211 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 212 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 213 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 214 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 215 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 216 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 217 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 218 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 219 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 220 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 221 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 222 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 223 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 224 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 225 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 226 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 227 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 228 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 229 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 230 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 231 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 232 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 233 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 234 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 235 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 236 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 237 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 238 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 239 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 240 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 241 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 242 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 243 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 244 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 245 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 246 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 247 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 248 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 249 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 250 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 251 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 252 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 253 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 254 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 255 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 256 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 257 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 258 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 259 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 260 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 261 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 262 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 263 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 264 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 265 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 266 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 267 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 268 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 269 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 270 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 271 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 272 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 273 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 274 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 275 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 276 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 277 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 278 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 279 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 280 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 281 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 282 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 283 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 284 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 285 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 286 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 287 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 288 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 289 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 290 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 291 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 292 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 293 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 294 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 295 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 296 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 297 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 298 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 299 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 300 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 301 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 302 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 303 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 304 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 305 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 306 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 307 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 308 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 309 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 310 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 311 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 312 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 313 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 314 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 315 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 316 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 317 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 318 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 319 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 320 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 321 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 322 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 323 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 324 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 325 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 326 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 327 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 328 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 329 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 330 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 331 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 332 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 333 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 334 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 335 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 336 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 337 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 338 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 339 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 340 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 341 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 342 */
    {0x00000000, 0x00000000, 0x43fa0000}, /* 343 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 344 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 345 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 346 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 347 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 348 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 349 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 350 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 351 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 352 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 353 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 354 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 355 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 356 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 357 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 358 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 359 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 360 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 361 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 362 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 363 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 364 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 365 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 366 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 367 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 368 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 369 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 370 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 371 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 372 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 373 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 374 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 375 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 376 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 377 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 378 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 379 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 380 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 381 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 382 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 383 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 384 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 385 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 386 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 387 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 388 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 389 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 390 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 391 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 392 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 393 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 394 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 395 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 396 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 397 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 398 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 399 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 400 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 401 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 402 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 403 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 404 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 405 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 406 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 407 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 408 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 409 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 410 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 411 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 412 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 413 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 414 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 415 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 416 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 417 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 418 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 419 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 420 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 421 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 422 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 423 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 424 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 425 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 426 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 427 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 428 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 429 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 430 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 431 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 432 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 433 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 434 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 435 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 436 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 437 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 438 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 439 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 440 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 441 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 442 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 443 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 444 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 445 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 446 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 447 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 448 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 449 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 450 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 451 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 452 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 453 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 454 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 455 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 456 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 457 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 458 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 459 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 460 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 461 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 462 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 463 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 464 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 465 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 466 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 467 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 468 */
    {0x00000000, 0x00000000, 0x43c80000}, /* 469 */
};

/* 0x101aff98 + 0x86 (0x101b001e): a weapon's weight (0x1011b531) */
const int32_t g_shellPartWeaponWeight[SHELL_PART_TYPES] = {
    2152, 1208, 3068, 1657, 1385, 1209, 1208, 13010, 2237, 1606, 3078, 1934, 1100, 1145, 1368, 9050,
    425, 390, 450, 620, 335, 956, 1050, 4600, 360, 390, 450, 630, 425, 940, 1055, 1820,
    200, 250, 300, 300, 300, 350, 350, 0, 200, 250, 300, 300, 200, 350, 350, 0,
    300, 600, 600, 600, 400, 1000, 1200, 0, 300, 250, 600, 600, 300, 1000, 1200, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    200, 500, 700, 1500, 600, 300, 350, 550, 1000, 25, 50, 50, 100, 200, 400, 600,
    175, 350, 700, 200, 400, 600, 1200, 600, 25, 50, 50, 100, 200, 400, 600, 175,
    350, 700, 200, 400, 600, 1200, 600, 500, 1000, 100, 150, 200, 600, 1200, 1600, 600,
    400, 400, 1500, 900, 1100, 50, 500, 800, 1200, 25, 50, 50, 100, 200, 400, 600,
    175, 350, 700, 200, 400, 600, 1200, 600, 200, 500, 700, 1200, 600, 300, 350, 550,
    400, 400, 1000, 1200, 1100, 500, 800, 200, 500, 700, 1200, 600, 300, 350, 550, 400,
    400, 1000, 1200, 1100, 600, 1200, 1600, 600, 1500, 2000, 25, 50, 50, 50, 200, 500,
    700, 1200, 600, 300, 350, 550, 400, 400, 1000, 1200, 1100, 600, 1200, 1600, 600, 1500,
    2000, 500, 800, 100, 200, 400, 600, 175, 350, 700, 500, 1000, 200, 400, 600, 1200,
    50, 50, 200, 500, 700, 1200, 600, 300, 350, 550, 400, 400, 1000, 1200, 1100, 600,
    1200, 1600, 600, 1500, 2000, 25, 50, 50, 50, 200, 500, 700, 1200, 600, 300, 350,
    550, 400, 400, 1000, 1200, 1100, 600, 1200, 1600, 600, 1500, 2000, 500, 800, 100, 200,
    400, 600, 175, 350, 700, 200, 400, 600, 500, 1000, 1200, 50, 50, 200, 500, 700,
    1200, 600, 300, 350, 550, 400, 400, 0, 1000, 1100, 600, 1200, 1600, 600, 1500, 2000,
    25, 50, 50, 50, 200, 500, 700, 1200, 600, 300, 350, 550, 400, 400, 1000, 1200,
    1100, 600, 1200, 1600, 600, 1500, 2000, 500, 800, 100, 200, 400, 600, 175, 350, 700,
    500, 1000, 200, 400, 600, 1200, 50, 50, 200, 500, 700, 1200, 600, 300, 350, 550,
    400, 400, 1000, 1200, 1100, 500, 800, 200, 500, 700, 1200, 600, 300, 350, 550, 400,
    400, 1000, 1200, 1100, 600, 1200, 1600, 600, 1500, 2000, 100, 200, 400, 600, 175, 350,
    700, 500, 1000, 200, 400, 600, 1200, 600, 25, 50, 50, 50, 200, 500, 700, 1200,
    600, 300, 0, 0, 400, 400, 1000, 1200, 1100, 600, 1200, 1600, 600, 1500, 2000, 100,
    200, 400, 600, 175, 350, 700, 500, 1000, 200, 400, 600, 1200, 600, 25, 50, 50,
    50, 200, 500, 700, 1200, 600, 300, 350, 550, 400, 400, 1000, 1200, 1100, 600, 1200,
    1600, 600, 1500, 2000, 100, 200, 400, 600, 175, 350, 700, 500, 1000, 200, 400, 600,
    1200, 600, 25, 50, 50, 50,
};

/* 0x101aff98 + 0x8a (0x101b0022): the part type's base load (0x1011a50d, 0x1011a730, 0x1011aa53, 0x1011ae52) */
const int32_t g_shellPartLoad[SHELL_PART_TYPES] = {
    4380, 5062, 5777, 6273, 6372, 6560, 6735, 21800, 4250, 5975, 5787, 6380, 5097, 6440, 6370, 15290,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    500, 800, 500, 500, 800, 1200, 1400, 0, 500, 800, 500, 500, 800, 1200, 1400, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
};

/* 0x101aff98 + 0x92 (0x101b002a): the part type's base structure (0x1011a245, 0x1011a81b, 0x1011ab8a, 0x1011b040) */
const int32_t g_shellPartStructure[SHELL_PART_TYPES] = {
    200, 250, 300, 350, 400, 600, 650, 1500, 200, 250, 300, 350, 400, 600, 650, 900,
    425, 440, 450, 620, 535, 950, 990, 1660, 360, 440, 450, 630, 630, 940, 970, 1120,
    80, 100, 120, 140, 160, 240, 260, 280, 80, 100, 120, 140, 160, 240, 260, 280,
    200, 250, 300, 350, 400, 600, 650, 700, 200, 250, 300, 350, 400, 600, 650, 700,
    240, 300, 350, 400, 450, 650, 700, 800, 240, 300, 350, 400, 450, 650, 700, 800,
    200, 240, 300, 400, 300, 200, 240, 300, 400, 40, 80, 100, 100, 100, 100, 100,
    160, 160, 160, 100, 100, 100, 160, 160, 40, 80, 100, 100, 100, 100, 100, 160,
    160, 160, 100, 100, 100, 160, 160, 240, 240, 100, 40, 60, 200, 240, 400, 200,
    120, 140, 160, 200, 180, 80, 160, 200, 160, 40, 80, 100, 100, 100, 100, 100,
    160, 160, 160, 100, 100, 100, 160, 160, 200, 240, 300, 400, 300, 200, 240, 300,
    120, 140, 400, 200, 180, 160, 200, 200, 240, 300, 400, 300, 200, 240, 300, 120,
    140, 400, 200, 180, 200, 240, 400, 200, 160, 200, 40, 80, 80, 100, 200, 240,
    300, 400, 300, 200, 240, 300, 120, 140, 400, 200, 180, 200, 240, 400, 200, 160,
    300, 160, 200, 100, 100, 100, 100, 160, 160, 160, 240, 240, 100, 100, 100, 160,
    80, 100, 200, 240, 300, 400, 300, 200, 240, 300, 120, 140, 400, 200, 180, 200,
    240, 400, 200, 160, 200, 40, 80, 80, 100, 200, 240, 300, 400, 300, 200, 240,
    300, 120, 140, 400, 200, 180, 200, 240, 400, 200, 160, 300, 160, 200, 100, 100,
    100, 100, 160, 160, 160, 240, 240, 100, 100, 100, 160, 80, 100, 200, 240, 300,
    400, 300, 200, 240, 300, 120, 140, 400, 200, 180, 200, 240, 400, 200, 160, 200,
    40, 80, 80, 100, 200, 240, 300, 400, 300, 200, 240, 300, 120, 140, 400, 200,
    180, 200, 240, 400, 200, 160, 300, 160, 200, 100, 100, 100, 100, 160, 160, 160,
    240, 240, 100, 100, 100, 160, 80, 100, 200, 240, 300, 400, 300, 200, 240, 300,
    120, 140, 400, 200, 180, 160, 200, 200, 240, 300, 400, 300, 200, 240, 300, 120,
    140, 400, 200, 180, 200, 240, 400, 200, 160, 300, 100, 100, 100, 100, 160, 160,
    160, 240, 240, 100, 100, 100, 160, 160, 40, 80, 80, 100, 200, 240, 300, 400,
    300, 200, 240, 300, 120, 140, 400, 200, 180, 200, 240, 400, 200, 160, 300, 100,
    100, 100, 100, 160, 160, 160, 240, 240, 100, 100, 100, 160, 160, 40, 80, 80,
    100, 200, 240, 300, 400, 300, 200, 240, 300, 120, 140, 400, 200, 180, 200, 240,
    400, 200, 160, 300, 100, 100, 100, 100, 160, 160, 160, 240, 240, 100, 100, 100,
    160, 160, 40, 80, 80, 100,
};

/* 0x101aff98 + 0x96 (0x101b002e): the part type's base strength (0x1011a30d, 0x1011a94f); a weapon's power */
const int32_t g_shellPartStrength[SHELL_PART_TYPES] = {
    0, 1, 1, 1, 2, 2, 3, 6, 0, 1, 0, 1, 2, 2, 3, 6,
    0, 0, 0, 1, 0, 3, 3, 3, 0, 0, 0, 1, 1, 2, 3, 3,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 2, 1, 2, 3, 4, 4, 5, 1, 2, 1, 2, 3, 4, 4, 5,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    85, 105, 155, 490, 1000, 50, 225, 400, 200, 15, 18, 9, 140, 140, 140, 140,
    325, 325, 325, 170, 170, 170, 750, 225, 15, 18, 9, 140, 140, 140, 140, 325,
    325, 325, 170, 170, 170, 750, 225, 400, 400, 225, 100, 625, 250, 450, 625, 200,
    145, 196, 400, 100, 260, 15, 225, 400, 225, 15, 18, 9, 140, 140, 140, 140,
    325, 325, 325, 170, 170, 170, 750, 225, 85, 105, 150, 490, 1000, 50, 225, 400,
    145, 196, 200, 100, 260, 225, 400, 85, 105, 150, 490, 1000, 50, 225, 400, 145,
    196, 200, 100, 260, 250, 450, 625, 200, 400, 225, 15, 18, 15, 9, 85, 105,
    150, 490, 1000, 50, 225, 400, 145, 196, 200, 100, 260, 250, 450, 625, 200, 400,
    225, 225, 400, 140, 140, 140, 140, 325, 325, 325, 400, 400, 170, 170, 170, 750,
    15, 9, 85, 105, 150, 490, 1000, 50, 225, 400, 145, 196, 200, 100, 260, 250,
    450, 625, 200, 400, 225, 15, 18, 15, 9, 85, 105, 150, 490, 1000, 50, 225,
    400, 145, 196, 200, 100, 260, 250, 450, 625, 200, 400, 225, 225, 400, 140, 140,
    140, 140, 325, 325, 325, 400, 400, 170, 170, 170, 750, 15, 9, 85, 105, 150,
    490, 1000, 50, 225, 400, 145, 196, 200, 100, 260, 250, 450, 625, 200, 400, 225,
    15, 18, 15, 9, 85, 105, 150, 490, 1000, 50, 225, 400, 145, 196, 200, 100,
    260, 250, 450, 625, 200, 400, 225, 225, 400, 140, 140, 140, 140, 324, 325, 325,
    400, 400, 170, 170, 170, 750, 15, 9, 85, 105, 150, 490, 1000, 50, 225, 400,
    145, 196, 200, 100, 260, 225, 400, 85, 105, 150, 490, 1000, 50, 225, 400, 145,
    196, 200, 100, 260, 250, 450, 625, 200, 400, 225, 140, 140, 140, 140, 325, 325,
    325, 400, 400, 170, 170, 170, 750, 225, 15, 18, 15, 9, 85, 105, 150, 490,
    1000, 50, 225, 400, 145, 196, 200, 100, 260, 250, 450, 625, 200, 400, 225, 140,
    140, 140, 140, 325, 325, 325, 400, 400, 170, 170, 170, 750, 225, 15, 18, 15,
    9, 85, 105, 150, 490, 1000, 50, 225, 400, 145, 196, 200, 100, 260, 250, 450,
    625, 200, 400, 225, 140, 140, 140, 140, 325, 325, 325, 400, 400, 170, 170, 170,
    750, 225, 15, 18, 15, 9,
};

/* 0x101aff98 + 0xa2 (0x101b003a): the part type's base top speed (0x1011a3e9, 0x1011acbe); a weapon's ammunition */
const int32_t g_shellPartMaxSpeed[SHELL_PART_TYPES] = {
    -10, -13, -14, -18, -20, -23, -24, -61, -10, -16, -14, -19, -20, -24, -22, -35,
    20, 20, 21, 24, 22, 31, 35, 68, 19, 20, 21, 24, 24, 30, 31, 43,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 2, 0, 0, 1, -2, -3, 0, 1, 2, 0, 0, 1, -2, -3, 0,
    240, 200, 120, 24, 12, 64, 60, 40, 60, 400, 200, 6, 8, 16, 24, 32,
    9, 18, 36, 10, 20, 30, 1, 2, 400, 200, 6, 8, 16, 24, 32, 9,
    18, 36, 10, 20, 30, 1, 2, 24, 48, 6, 3, 3, 40, 30, 12, 60,
    40, 35, 10, 40, 60, 9, 12, 6, 12, 400, 200, 6, 8, 16, 24, 32,
    9, 18, 36, 10, 20, 30, 1, 2, 600, 400, 300, 24, 20, 40, 60, 40,
    100, 75, 50, 100, 200, 20, 15, 700, 500, 400, 24, 20, 40, 60, 40, 100,
    75, 50, 100, 200, 40, 30, 12, 60, 50, 100, 1200, 600, 12, 10, 600, 400,
    300, 24, 20, 40, 60, 40, 100, 75, 50, 100, 200, 50, 30, 12, 60, 50,
    30, 20, 15, 8, 16, 24, 32, 9, 18, 36, 24, 48, 10, 20, 30, 8,
    12, 10, 600, 400, 300, 24, 20, 40, 60, 40, 100, 75, 50, 100, 200, 50,
    30, 12, 60, 50, 100, 1200, 600, 12, 10, 600, 400, 300, 24, 20, 40, 60,
    40, 100, 75, 50, 100, 200, 50, 30, 12, 60, 50, 30, 20, 15, 8, 16,
    24, 32, 9, 18, 36, 24, 48, 10, 20, 30, 8, 12, 10, 700, 500, 400,
    24, 20, 40, 60, 40, 100, 75, 50, 100, 200, 50, 30, 12, 60, 50, 100,
    1200, 600, 12, 10, 600, 400, 300, 24, 20, 40, 60, 40, 100, 75, 50, 100,
    200, 50, 30, 12, 60, 50, 30, 20, 15, 8, 16, 24, 32, 9, 18, 36,
    24, 48, 10, 20, 30, 8, 12, 10, 250, 200, 150, 24, 20, 40, 60, 40,
    100, 75, 50, 100, 200, 20, 15, 250, 200, 150, 24, 20, 40, 60, 40, 100,
    75, 50, 100, 200, 50, 30, 12, 60, 50, 30, 8, 16, 24, 32, 9, 18,
    36, 24, 48, 10, 20, 30, 4, 4, 1200, 600, 12, 10, 250, 200, 150, 24,
    20, 40, 60, 40, 100, 75, 50, 100, 200, 50, 30, 12, 60, 50, 30, 8,
    16, 24, 32, 9, 18, 36, 24, 48, 10, 20, 30, 4, 4, 1200, 600, 12,
    10, 250, 200, 150, 24, 20, 40, 60, 40, 100, 75, 50, 100, 200, 50, 30,
    12, 60, 50, 30, 8, 16, 24, 32, 9, 18, 36, 24, 48, 10, 20, 30,
    4, 4, 1200, 600, 12, 10,
};

/* 0x101aff98 + 0xa6 (0x101b003e): a weapon's ammunition kind (2, 3, 4: its ammunition can be chosen; 0xf .. 0x1a
 * pick its salvo, 0x1011b472); the other parts' base speed (0x1011a449, 0x1011a614, 0x1011ad4e) */
const int32_t g_shellPartAmmoKind[SHELL_PART_TYPES] = {
    15, 15, 15, 15, 15, 10, 10, 7, 15, 15, 15, 15, 15, 10, 10, 10,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    3, 4, 5, 6, 7, 8, 9, 9, 3, 4, 5, 6, 7, 8, 9, 9,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    2, 3, 4, 5, 6, 7, 13, 14, 36, 0, 1, 12, 15, 16, 17, 18,
    19, 20, 21, 24, 25, 26, 27, 41, 0, 1, 12, 15, 16, 17, 18, 19,
    20, 21, 24, 25, 26, 27, 41, 22, 23, 28, 38, 39, 29, 30, 31, 32,
    33, 34, 35, 37, 40, 9, 10, 11, 41, 0, 1, 12, 15, 16, 17, 18,
    19, 20, 21, 24, 25, 26, 27, 41, 2, 3, 4, 5, 6, 7, 13, 14,
    33, 34, 36, 37, 40, 10, 11, 2, 3, 4, 5, 6, 7, 13, 14, 33,
    34, 36, 37, 40, 29, 30, 31, 32, 35, 37, 0, 1, 9, 12, 2, 3,
    4, 5, 6, 7, 13, 14, 33, 34, 36, 37, 40, 29, 30, 31, 32, 35,
    45, 10, 11, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27,
    9, 12, 2, 3, 4, 5, 6, 7, 13, 14, 33, 34, 36, 37, 40, 29,
    30, 31, 32, 35, 37, 0, 1, 9, 12, 2, 3, 4, 5, 6, 7, 13,
    14, 33, 34, 36, 37, 40, 29, 30, 31, 32, 35, 45, 10, 11, 15, 16,
    17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 9, 12, 2, 3, 4,
    5, 6, 7, 13, 14, 33, 34, 36, 37, 40, 29, 30, 31, 32, 35, 37,
    0, 1, 9, 12, 2, 3, 4, 5, 6, 7, 13, 14, 33, 34, 36, 37,
    40, 29, 30, 31, 32, 35, 45, 10, 11, 15, 16, 17, 18, 19, 20, 21,
    22, 23, 24, 25, 26, 27, 9, 12, 2, 3, 4, 5, 6, 7, 13, 14,
    33, 34, 36, 37, 40, 10, 11, 2, 3, 4, 5, 6, 7, 13, 14, 33,
    34, 36, 37, 40, 29, 30, 31, 32, 35, 45, 15, 16, 17, 18, 19, 20,
    21, 22, 23, 24, 25, 26, 27, 41, 0, 1, 9, 12, 2, 3, 4, 5,
    6, 7, 13, 14, 33, 34, 36, 37, 40, 29, 30, 31, 32, 35, 45, 15,
    16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 41, 0, 1, 9,
    12, 2, 3, 4, 5, 6, 7, 13, 14, 33, 34, 36, 37, 40, 29, 30,
    31, 32, 35, 45, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26,
    27, 41, 0, 1, 9, 12,
};

/* 0x101ef470: each part type's weight (the 12-byte records' first word) */
const int32_t g_shellPartWeight[SHELL_PART_TYPES] = {
    2152, 1208, 3068, 1657, 1385, 1209, 1208, 13010, 2237, 1606, 3078, 1934, 1100, 1145, 1368, 9050,
    425, 390, 450, 620, 335, 956, 1050, 4600, 360, 390, 450, 630, 425, 940, 1055, 1820,
    200, 250, 300, 300, 300, 350, 350, 0, 200, 250, 300, 300, 200, 350, 350, 0,
    300, 600, 600, 600, 400, 1000, 1200, 0, 300, 250, 600, 600, 300, 1000, 1200, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    200, 500, 700, 1500, 600, 300, 350, 550, 1000, 25, 50, 50, 100, 200, 400, 600,
    175, 350, 700, 200, 400, 600, 1200, 600, 25, 50, 50, 100, 200, 400, 600, 175,
    350, 700, 200, 400, 600, 1200, 600, 500, 1000, 100, 150, 200, 600, 1200, 1600, 600,
    400, 400, 1500, 900, 1100, 50, 500, 800, 1200, 25, 50, 50, 100, 200, 400, 600,
    175, 350, 700, 200, 400, 600, 1200, 600, 200, 500, 700, 1200, 600, 300, 350, 550,
    400, 400, 1000, 1200, 1100, 500, 800, 200, 500, 700, 1200, 600, 300, 350, 550, 400,
    400, 1000, 1200, 1100, 600, 1200, 1600, 600, 1500, 2000, 25, 50, 50, 50, 200, 500,
    700, 1200, 600, 300, 350, 550, 400, 400, 1000, 1200, 1100, 600, 1200, 1600, 600, 1500,
    2000, 500, 800, 100, 200, 400, 600, 175, 350, 700, 500, 1000, 200, 400, 600, 1200,
    50, 50, 200, 500, 700, 1200, 600, 300, 350, 550, 400, 400, 1000, 1200, 1100, 600,
    1200, 1600, 600, 1500, 2000, 25, 50, 50, 50, 200, 500, 700, 1200, 600, 300, 350,
    550, 400, 400, 1000, 1200, 1100, 600, 1200, 1600, 600, 1500, 2000, 500, 800, 100, 200,
    400, 600, 175, 350, 700, 200, 400, 600, 500, 1000, 1200, 50, 50, 200, 500, 700,
    1200, 600, 300, 350, 550, 400, 400, 0, 1000, 1100, 600, 1200, 1600, 600, 1500, 2000,
    25, 50, 50, 50, 200, 500, 700, 1200, 600, 300, 350, 550, 400, 400, 1000, 1200,
    1100, 600, 1200, 1600, 600, 1500, 2000, 500, 800, 100, 200, 400, 600, 175, 350, 700,
    500, 1000, 200, 400, 600, 1200, 50, 50, 200, 500, 700, 1200, 600, 300, 350, 550,
    400, 400, 1000, 1200, 1100, 500, 800, 200, 500, 700, 1200, 600, 300, 350, 550, 400,
    400, 1000, 1200, 1100, 600, 1200, 1600, 600, 1500, 2000, 100, 200, 400, 600, 175, 350,
    700, 500, 1000, 200, 400, 600, 1200, 600, 25, 50, 50, 50, 200, 500, 700, 1200,
    600, 300, 0, 0, 400, 400, 1000, 1200, 1100, 600, 1200, 1600, 600, 1500, 2000, 100,
    200, 400, 600, 175, 350, 700, 500, 1000, 200, 400, 600, 1200, 600, 25, 50, 50,
    50, 200, 500, 700, 1200, 600, 300, 350, 550, 400, 400, 1000, 1200, 1100, 600, 1200,
    1600, 600, 1500, 2000, 100, 200, 400, 600, 175, 350, 700, 500, 1000, 200, 400, 600,
    1200, 600, 25, 50, 50, 50,
};

/* 0x101f0a78: the weight a level index adds (8-byte records, +0) */
const int32_t g_shellLevelWeight[SHELL_PRIORITY_LEVELS] = {
    1, 1, 1, 400, 100, 200, 0, 200, 300, 50, 0, 100, 100, 200, 0, 100,
    150, 100, 50, 200, 400, 600, 100, 100, 0, 300, 200, 200, 100, 0, 400, 600,
    50, 100, 50, 50, 300, 50, 10, 20, 50, 200, 400, 300, 20, 0, 500, 0,
};

/* 0x101f0a7c: the load a level index adds (8-byte records, +4) */
const int32_t g_shellLevelLoad[SHELL_PRIORITY_LEVELS] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 50, 0, 100, 400, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 300, 0, 0, 500, 0, 0, 0, 0, 0,
    300, 400, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x101c3824 + i * 0x98 (record +0): a material's weight (the editor's two material spinners pick the records) */
const int32_t g_shellMaterialWeight[SHELL_PRIORITY_LEVELS] = {
    1, 1, 1, 400, 100, 200, 0, 200, 300, 50, 0, 100, 100, 200, 0, 100,
    150, 100, 50, 200, 400, 600, 100, 100, 0, 300, 200, 200, 100, 0, 400, 600,
    50, 100, 50, 50, 300, 50, 10, 20, 50, 200, 400, 300, 20, 0, 500, 0,
};

/* 0x101c382c + i * 0x98 (record +8) */
const int32_t g_shellMaterialAmount[SHELL_PRIORITY_LEVELS] = {
    0, 5, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x101c3830 + i * 0x98 (record +0xc): the structure a level index adds */
const int32_t g_shellLevelStructure[SHELL_PRIORITY_LEVELS] = {
    0, 0, 0, 300, 50, 150, -50, 0, 100, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 50, 100, 150, 0, 0, 0, 0, 50, 50, 75, 100, 200, 300,
    50, 50, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x101c3834 + i * 0x98 (record +0x10): the factor a level index multiplies the structure by */
const float g_shellLevelStructureFactor[SHELL_PRIORITY_LEVELS] = {
    1.0f, 0.75f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
};

/* 0x101c3838 + i * 0x98 (record +0x14): the strength a level index adds */
const int32_t g_shellLevelStrength[SHELL_PRIORITY_LEVELS] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 0, 1,
    2, 1, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0,
};

/* 0x101c3840 + i * 0x98 (record +0x1c): the top speed a level index adds */
const int32_t g_shellLevelMaxSpeed[SHELL_PRIORITY_LEVELS] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 1, 0, -1, -1,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -2, 0,
};

/* 0x101c3844 + i * 0x98 (record +0x20): the speed a level index adds */
const int32_t g_shellLevelSpeed[SHELL_PRIORITY_LEVELS] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -2, 0,
};

/* 0x101c37b8 + i * 0x98: the part popups' records (gear.h ShellUpgrade: name, long name, +0x64 offered, +0x6c weight,
   +0x70 max load, +0x78 structure, +0x80 strength, +0x84 stealth, +0x88 max speed, +0x8c speed, +0x90 sensors) and
   0x101ef3a0 + i * 4, the combat priority each needs (read from HGSHELL.DLL 1.2) */
const ShellUpgrade g_shellUpgrades[SHELL_UPGRADES] = {
    {"Durasheet", "Durasheet", 1, 1, 0, 0, 0, 0, 0, 0, 0, 0},  /* 0x0 */
    {"Armoplast", "Armoplast", 1, 1, 0, 0, 0, 0, 0, 0, 0, 0},  /* 0x1 */
    {"Duranium", "Duranium", 1, 1, 0, 0, 0, 2, 0, 0, 0, 18},  /* 0x2 */
    {"Alloy", "Alloy", 1, 400, 0, 300, 0, 0, 0, 0, 0, 0},  /* 0x3 */
    {"Ceramics", "Ceramics", 1, 100, 0, 50, 0, 0, 0, 0, 0, 0},  /* 0x4 */
    {"Composite", "Composite", 1, 200, 0, 150, 0, 0, 0, 0, 0, 0},  /* 0x5 */
    {"Carbon Skel", "Carbon Skeleton", 1, 0, 0, -50, 0, 0, 0, 0, 0, 0},  /* 0x6 */
    {"Titanium Skel", "Titanium Skeleton", 1, 200, 0, 0, 0, 0, 0, 0, 0, 2},  /* 0x7 */
    {"Plasteel Skel", "Plasteel Skeleton", 1, 300, 0, 100, 0, 0, 0, 0, 0, 5},  /* 0x8 */
    {"Shielded Elec", "Shielded Electronics", 1, 50, 0, 0, 0, 0, 0, 0, 0, 9},  /* 0x9 */
    {"Exposed Elec", "Exposed Electronics", 1, 0, 50, 0, 0, 0, 0, 0, 0, 0},  /* 0xa */
    {"Std Hydraulics", "Standard Hydraulics", 1, 100, 0, 0, 0, 0, 0, 0, 0, 0},  /* 0xb */
    {"Advd Hydraulics", "Advanced Hydraulics", 1, 100, 100, 0, 1, 0, 0, 0, 0, 13},  /* 0xc */
    {"Hvy Hydraulics", "Heavy Hydraulics", 1, 200, 400, 0, 2, 0, 0, 0, 0, 8},  /* 0xd */
    {"Lt Actuator", "Light Actuator", 1, 0, 0, 0, 0, 0, 0, 0, 0, 0},  /* 0xe */
    {"Std Actuator", "Standard Actuator", 1, 100, 0, 0, 1, 0, 0, 0, 0, 0},  /* 0xf */
    {"Hvy Actuator", "Heavy Actuator", 1, 150, 0, 0, 2, 0, 0, 0, 0, 8},  /* 0x10 */
    {"Adv. Actuator", "Advanced Actuator", 1, 100, 0, 0, 1, 0, 0, 0, 0, 4},  /* 0x11 */
    {"Exp. Actuator", "Experimental Actuator", 1, 50, 0, 0, 2, 0, 0, 0, 0, 19},  /* 0x12 */
    {"Lt Support", "Light Supports", 1, 200, 0, 50, 0, 0, 0, 0, 0, 0},  /* 0x13 */
    {"Med Support", "Medium Supports", 1, 400, 0, 100, 0, 0, 0, 0, 0, 3},  /* 0x14 */
    {"Hvy Support", "Heavy Supports", 1, 600, 0, 150, 0, 0, 0, 0, 0, 8},  /* 0x15 */
    {"Std Hydra", "Standard Hydraulics", 1, 100, 0, 0, 0, 0, 0, 0, 0, 0},  /* 0x16 */
    {"Hvy Hydra", "Heavy Hydraulics", 1, 100, 300, 0, 1, 0, 0, 0, 0, 8},  /* 0x17 */
    {"Lt Actuator", "Light Actuator", 1, 0, 0, 0, 0, 0, 0, 0, 0, 0},  /* 0x18 */
    {"Strd Actuator", "Standard Actuator", 1, 300, 0, 0, 0, 0, 1, 0, 0, 0},  /* 0x19 */
    {"Hvy Actuator", "Heavy Actuator", 1, 200, 500, 50, 0, 0, 0, 0, 0, 8},  /* 0x1a */
    {"Adv. Actuator", "Advanced Actuator", 1, 200, 0, 50, 0, 0, 1, 0, 0, 4},  /* 0x1b */
    {"Exp. Actuator", "Experimental Actuator", 1, 100, 0, 75, 0, 0, 1, 0, 0, 19},  /* 0x1c */
    {"Lt Support", "Light Supports", 1, 0, 0, 100, 0, 0, 0, 0, 0, 0},  /* 0x1d */
    {"Med Support", "Medium Supports", 1, 400, 0, 200, 0, 0, -1, 0, 0, 3},  /* 0x1e */
    {"Hvy Support", "Heavy Supports", 1, 600, 0, 300, 0, 0, -1, 0, 0, 8},  /* 0x1f */
    {"Std Hydra", "Standard Hydraulics", 1, 50, 300, 50, 0, 0, 0, 0, 0, 0},  /* 0x20 */
    {"Hvy Hydra", "Heavy Hydraulics", 1, 100, 400, 50, 0, 0, 0, 0, 0, 8},  /* 0x21 */
    {"Infrared", "Infrared", 1, 50, 0, 0, 0, 0, 0, 0, 1, 0},  /* 0x22 */
    {"Low-light", "Low-light", 1, 50, 0, 0, 0, 0, 0, 0, 1, 0},  /* 0x23 */
    {"Adv. Radar", "Advanced Radar", 1, 300, 0, 0, 0, 0, 0, 0, 2, 5},  /* 0x24 */
    {"Seismic Sensor", "Seismic Sensor", 0, 50, 0, 0, 0, 0, 0, 0, 1, 2},  /* 0x25 */
    {"Autopilot", "Autopilot", 1, 10, 0, 0, 0, 0, 0, 0, 0, 3},  /* 0x26 */
    {"Fire-Control", "Backup Fire-Control", 1, 20, 0, 0, 0, 0, 0, 0, 0, 4},  /* 0x27 */
    {"Backup Sensors", "Backup Sensors", 1, 50, 0, 0, 0, 0, 0, 0, 0, 7},  /* 0x28 */
    {"Satellite", "Satellite Uplink", 1, 200, 0, 0, 0, 0, 0, 0, 0, 16},  /* 0x29 */
    {"Stealth", "Stealth Pod", 1, 400, 0, 0, 0, 3, 0, 0, 0, 9},  /* 0x2a */
    {"Adv. Sensors", "Advanced Sensors", 1, 300, 0, 0, 0, -3, 0, 0, 3, 17},  /* 0x2b */
    {"Medical", "Emergency Medical", 1, 20, 0, 0, 0, 0, 0, 0, 0, 13},  /* 0x2c */
    {"Normal", "Normal", 1, 0, 0, 0, 0, 0, 0, 0, 0, 0},  /* 0x2d */
    {"Electric", "Electric", 1, 500, 0, 0, -1, 4, -2, -2, 0, 0},  /* 0x2e */
    {"NORMAL", "NORMAL", 1, 0, 0, 0, 0, 0, 0, 0, 0, 0},  /* 0x2f */
    {"AT", "Anti-Tank", 1, 50, 0, 0, 0, 0, 0, 0, 0, 2},  /* 0x30 */
    {"HEAT", "Explosive", 1, 100, 0, 0, 0, 0, 0, 0, 0, 19},  /* 0x31 */
    {"APDS", "Anti-Armor", 1, 0, 0, 0, 0, 0, 0, 0, 0, 22},  /* 0x32 */
    {"Jump Jets", "Jump Jets", 1, 500, 0, 0, 0, 0, 0, 0, 0, 8},  /* 0x33 */
};
