// Original scene hierarchy; UI layout is implemented by presentation/ui.js.
export const SCENES = {
  "Game": [
    {
      "id": "50",
      "name": "Beach Ball",
      "active": 1,
      "layer": 0,
      "parent": "0",
      "position": {
        "x": 6.39,
        "y": -0.31,
        "z": 0
      },
      "scale": {
        "x": 1.5,
        "y": 1.5,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": [
        {
          "type": "SpriteRenderer",
          "data": {
            "sprite": "Beach Ball",
            "color": {
              "r": 1,
              "g": 1,
              "b": 1,
              "a": 1
            },
            "order": 0,
            "flipX": 0,
            "flipY": 0
          }
        },
        {
          "type": "CircleCollider2D",
          "data": {
            "serializedVersion": 2,
            "m_Enabled": 1,
            "m_Density": 1,
            "m_Material": {
              "fileID": 6200000,
              "guid": "f91abe0b104a8e34b8a286fb341714fd",
              "type": 2
            },
            "m_IsTrigger": 0,
            "m_UsedByEffector": 0,
            "m_UsedByComposite": 0,
            "m_Offset": {
              "x": 0,
              "y": 0
            },
            "m_Radius": 0.3125
          }
        },
        {
          "type": "Rigidbody2D",
          "data": {
            "serializedVersion": 4,
            "m_BodyType": 0,
            "m_Simulated": 1,
            "m_UseFullKinematicContacts": 0,
            "m_UseAutoMass": 0,
            "m_Mass": 0.1,
            "m_LinearDrag": 0.5,
            "m_AngularDrag": 0.05,
            "m_GravityScale": 1,
            "m_Material": {
              "fileID": 0
            },
            "m_Interpolate": 0,
            "m_SleepingMode": 1,
            "m_CollisionDetection": 0,
            "m_Constraints": 0
          }
        }
      ]
    },
    {
      "id": "51",
      "name": "TubeFront",
      "active": 1,
      "layer": 0,
      "parent": "61",
      "position": {
        "x": -1.25,
        "y": 0.25,
        "z": 0
      },
      "scale": {
        "x": 0.5,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 1,
      "components": [
        {
          "type": "BoxCollider2D",
          "data": {
            "serializedVersion": 2,
            "m_Enabled": 1,
            "m_Density": 1,
            "m_Material": {
              "fileID": 6200000,
              "guid": "f91abe0b104a8e34b8a286fb341714fd",
              "type": 2
            },
            "m_IsTrigger": 0,
            "m_UsedByEffector": 0,
            "m_UsedByComposite": 0,
            "m_Offset": {
              "x": 0,
              "y": 0
            },
            "m_AutoTiling": 0,
            "m_Size": {
              "x": 1,
              "y": 1
            },
            "m_EdgeRadius": 0
          }
        }
      ]
    },
    {
      "id": "52",
      "name": "Background (5)",
      "active": 1,
      "layer": 0,
      "parent": "65",
      "position": {
        "x": -31.9998,
        "y": 0,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 4,
      "components": [
        {
          "type": "SpriteRenderer",
          "data": {
            "sprite": "BackgroundT New",
            "color": {
              "r": 1,
              "g": 1,
              "b": 1,
              "a": 0.828
            },
            "order": -1,
            "flipX": 0,
            "flipY": 0
          }
        }
      ]
    },
    {
      "id": "53",
      "name": "TubeFront",
      "active": 1,
      "layer": 0,
      "parent": "73",
      "position": {
        "x": -1.25,
        "y": 0.25,
        "z": 0
      },
      "scale": {
        "x": 0.5,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 1,
      "components": [
        {
          "type": "BoxCollider2D",
          "data": {
            "serializedVersion": 2,
            "m_Enabled": 1,
            "m_Density": 1,
            "m_Material": {
              "fileID": 6200000,
              "guid": "f91abe0b104a8e34b8a286fb341714fd",
              "type": 2
            },
            "m_IsTrigger": 0,
            "m_UsedByEffector": 0,
            "m_UsedByComposite": 0,
            "m_Offset": {
              "x": 0,
              "y": 0
            },
            "m_AutoTiling": 0,
            "m_Size": {
              "x": 1,
              "y": 1
            },
            "m_EdgeRadius": 0
          }
        }
      ]
    },
    {
      "id": "54",
      "name": "Scripts",
      "active": 1,
      "layer": 0,
      "parent": "0",
      "position": {
        "x": 0,
        "y": 0,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": [
        {
          "type": "MonoBehaviour",
          "data": {
            "distanceText": {
              "fileID": 156
            },
            "spawnPoints": {
              "fileID": 62
            },
            "playerObj": {
              "fileID": 1709254077376921,
              "guid": "47370aede55b111448fb79d9e6386eeb",
              "type": 2
            },
            "playerInputs": [
              119,
              105,
              122,
              109
            ],
            "playerSkinColors": [
              {
                "r": 0.9779411554336548,
                "g": 0.918360710144043,
                "b": 0.7909818291664124,
                "a": 1.0
              },
              {
                "r": 0.9176470637321472,
                "g": 0.8039215803146362,
                "b": 0.5607843399047852,
                "a": 1.0
              },
              {
                "r": 0.7720588445663452,
                "g": 0.6508476138114929,
                "b": 0.39170631766319275,
                "a": 1.0
              },
              {
                "r": 0.654411792755127,
                "g": 0.5302025675773621,
                "b": 0.2646518349647522,
                "a": 1.0
              },
              {
                "r": 0.31617647409439087,
                "g": 0.22356660664081573,
                "b": 0.02557310275733471,
                "a": 1.0
              }
            ],
            "gameOverMenu": {
              "fileID": 42
            },
            "playerColorObj": {
              "fileID": 1709254077376921,
              "guid": "578eeeae46d97564daee783a5588615a",
              "type": 2
            },
            "players": [],
            "script": "Gamemanager"
          }
        },
        {
          "type": "MonoBehaviour",
          "data": {
            "Objects": [
              {
                "obj": {
                  "fileID": 1709254077376921,
                  "guid": "94346f7cd3e6b2948b74ad7b526f0781",
                  "type": 2
                },
                "minY": 0.0,
                "randomPosX": {
                  "x": 0.0,
                  "y": 0.0
                },
                "randomPosY": {
                  "x": 0.0,
                  "y": 0.0
                },
                "setPos": {
                  "x": 0.0,
                  "y": 0.0
                },
                "startVelocity": {
                  "x": 0.0,
                  "y": 0.0
                }
              },
              {
                "obj": {
                  "fileID": 1709254077376921,
                  "guid": "1951cfa250765e84eab70210a74abb3b",
                  "type": 2
                },
                "minY": 2.0,
                "randomPosX": {
                  "x": 0.0,
                  "y": 0.0
                },
                "randomPosY": {
                  "x": 1.0,
                  "y": 7.5
                },
                "setPos": {
                  "x": 0.0,
                  "y": 0.0
                },
                "startVelocity": {
                  "x": 5.0,
                  "y": 0.0
                }
              },
              {
                "obj": {
                  "fileID": 1709254077376921,
                  "guid": "a81327d31b0d4ae4ab9e37c5eb3708db",
                  "type": 2
                },
                "minY": -3.0,
                "randomPosX": {
                  "x": 0.0,
                  "y": 0.0
                },
                "randomPosY": {
                  "x": 0.0,
                  "y": 0.0
                },
                "setPos": {
                  "x": 0.0,
                  "y": 0.0
                },
                "startVelocity": {
                  "x": 0.0,
                  "y": 0.0
                }
              },
              {
                "obj": {
                  "fileID": 1709254077376921,
                  "guid": "81f63aba93db19b489a42fc816dd2182",
                  "type": 2
                },
                "minY": -3.0,
                "randomPosX": {
                  "x": 0.0,
                  "y": 0.0
                },
                "randomPosY": {
                  "x": 0.0,
                  "y": 0.0
                },
                "setPos": {
                  "x": 0.0,
                  "y": 0.0
                },
                "startVelocity": {
                  "x": 0.0,
                  "y": 0.0
                }
              },
              {
                "obj": {
                  "fileID": 1709254077376921,
                  "guid": "890d65950abaaf34b9f265ca2da42901",
                  "type": 2
                },
                "minY": -3.0,
                "randomPosX": {
                  "x": -1.5,
                  "y": 8.0
                },
                "randomPosY": {
                  "x": 0.0,
                  "y": 0.0
                },
                "setPos": {
                  "x": 0.0,
                  "y": -4.5
                },
                "startVelocity": {
                  "x": 0.0,
                  "y": 17.5
                }
              }
            ],
            "script": "ObjectSpawn"
          }
        },
        {
          "type": "MonoBehaviour",
          "data": {
            "SplashObj": {
              "fileID": 1709254077376921,
              "guid": "5fb60c90c17777a48aadf0fb4d92ef10",
              "type": 2
            },
            "script": "SplashManager"
          }
        },
        {
          "type": "MonoBehaviour",
          "data": {
            "pauseButton": {
              "fileID": 19
            },
            "script": "ReadyUp"
          }
        },
        {
          "type": "MonoBehaviour",
          "data": {
            "sounds": {
              "fileID": 1709254077376921,
              "guid": "1d6d6c0ababe6f74b90ef8509f2794cc",
              "type": 2
            },
            "buttonSound": {
              "fileID": 0
            },
            "script": "SoundManager"
          }
        }
      ]
    },
    {
      "id": "55",
      "name": "Background (2)",
      "active": 1,
      "layer": 0,
      "parent": "65",
      "position": {
        "x": -21.3332,
        "y": 0,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 1,
      "components": [
        {
          "type": "SpriteRenderer",
          "data": {
            "sprite": "BackgroundT New",
            "color": {
              "r": 1,
              "g": 1,
              "b": 1,
              "a": 0.828
            },
            "order": -1,
            "flipX": 0,
            "flipY": 0
          }
        }
      ]
    },
    {
      "id": "56",
      "name": "Line",
      "active": 1,
      "layer": 0,
      "parent": "58",
      "position": {
        "x": -10,
        "y": 0,
        "z": 0
      },
      "scale": {
        "x": 20,
        "y": 0.15,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": [
        {
          "type": "MonoBehaviour",
          "data": {
            "lineLength": 15.0,
            "lineHieght": 0.0,
            "script": "Line"
          }
        }
      ]
    },
    {
      "id": "57",
      "name": "SpawnPoint (2)",
      "active": 1,
      "layer": 0,
      "parent": "62",
      "position": {
        "x": 3.5,
        "y": -1.8,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 1,
      "components": []
    },
    {
      "id": "58",
      "name": "LineHolder",
      "active": 1,
      "layer": 0,
      "parent": "73",
      "position": {
        "x": -1.491,
        "y": 0.29999995,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": []
    },
    {
      "id": "59",
      "name": "EventSystem",
      "active": 1,
      "layer": 0,
      "parent": "0",
      "position": {
        "x": 0,
        "y": 0,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": []
    },
    {
      "id": "60",
      "name": "Background (3)",
      "active": 1,
      "layer": 0,
      "parent": "65",
      "position": {
        "x": 10.666667,
        "y": 0,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 2,
      "components": [
        {
          "type": "SpriteRenderer",
          "data": {
            "sprite": "BackgroundT New",
            "color": {
              "r": 1,
              "g": 1,
              "b": 1,
              "a": 0.828
            },
            "order": -1,
            "flipX": 0,
            "flipY": 0
          }
        }
      ]
    },
    {
      "id": "61",
      "name": "Tube ",
      "active": 1,
      "layer": 0,
      "parent": "0",
      "position": {
        "x": 4,
        "y": -2.25,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": [
        {
          "type": "SpriteRenderer",
          "data": {
            "sprite": "Tube1",
            "color": {
              "r": 1,
              "g": 0.16176468,
              "b": 0.16176468,
              "a": 1
            },
            "order": 0,
            "flipX": 0,
            "flipY": 0
          }
        },
        {
          "type": "BoxCollider2D",
          "data": {
            "serializedVersion": 2,
            "m_Enabled": 1,
            "m_Density": 1,
            "m_Material": {
              "fileID": 6200000,
              "guid": "f91abe0b104a8e34b8a286fb341714fd",
              "type": 2
            },
            "m_IsTrigger": 0,
            "m_UsedByEffector": 0,
            "m_UsedByComposite": 0,
            "m_Offset": {
              "x": 0,
              "y": -0.5
            },
            "m_AutoTiling": 0,
            "m_Size": {
              "x": 3,
              "y": 0.5
            },
            "m_EdgeRadius": 0
          }
        },
        {
          "type": "Rigidbody2D",
          "data": {
            "serializedVersion": 4,
            "m_BodyType": 0,
            "m_Simulated": 1,
            "m_UseFullKinematicContacts": 0,
            "m_UseAutoMass": 0,
            "m_Mass": 1,
            "m_LinearDrag": 0,
            "m_AngularDrag": 0,
            "m_GravityScale": 1.5,
            "m_Material": {
              "fileID": 0
            },
            "m_Interpolate": 0,
            "m_SleepingMode": 1,
            "m_CollisionDetection": 0,
            "m_Constraints": 4
          }
        },
        {
          "type": "MonoBehaviour",
          "data": {
            "Speed": 0.0,
            "ajustSpeed": 1,
            "script": "Tube"
          }
        }
      ]
    },
    {
      "id": "62",
      "name": "SpawnPoints",
      "active": 1,
      "layer": 0,
      "parent": "0",
      "position": {
        "x": 0,
        "y": 0,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": []
    },
    {
      "id": "63",
      "name": "SpawnPoint (4)",
      "active": 1,
      "layer": 0,
      "parent": "62",
      "position": {
        "x": 4.5,
        "y": -1.8,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 3,
      "components": []
    },
    {
      "id": "64",
      "name": "TubeBack",
      "active": 1,
      "layer": 0,
      "parent": "73",
      "position": {
        "x": 1.1875,
        "y": 0,
        "z": 0
      },
      "scale": {
        "x": 0.625,
        "y": 0.5,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 2,
      "components": [
        {
          "type": "BoxCollider2D",
          "data": {
            "serializedVersion": 2,
            "m_Enabled": 1,
            "m_Density": 1,
            "m_Material": {
              "fileID": 6200000,
              "guid": "f91abe0b104a8e34b8a286fb341714fd",
              "type": 2
            },
            "m_IsTrigger": 0,
            "m_UsedByEffector": 0,
            "m_UsedByComposite": 0,
            "m_Offset": {
              "x": 0,
              "y": 0
            },
            "m_AutoTiling": 0,
            "m_Size": {
              "x": 1,
              "y": 1
            },
            "m_EdgeRadius": 0
          }
        }
      ]
    },
    {
      "id": "65",
      "name": "Background",
      "active": 1,
      "layer": 0,
      "parent": "0",
      "position": {
        "x": 0,
        "y": 0,
        "z": 20
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": [
        {
          "type": "SpriteRenderer",
          "data": {
            "sprite": "BackgroundT New",
            "color": {
              "r": 1,
              "g": 1,
              "b": 1,
              "a": 0.828
            },
            "order": -1,
            "flipX": 0,
            "flipY": 0
          }
        }
      ]
    },
    {
      "id": "66",
      "name": "WaveFlat",
      "active": 1,
      "layer": 4,
      "parent": "0",
      "position": {
        "x": -4950,
        "y": -5.5,
        "z": 0
      },
      "scale": {
        "x": 10000,
        "y": 5,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": [
        {
          "type": "SpriteRenderer",
          "data": {
            "sprite": "WaveFlat",
            "color": {
              "r": 0.11764707,
              "g": 0.3137255,
              "b": 0.76470596,
              "a": 1
            },
            "order": 0,
            "flipX": 0,
            "flipY": 0
          }
        },
        {
          "type": "BoxCollider2D",
          "data": {
            "serializedVersion": 2,
            "m_Enabled": 1,
            "m_Density": 1,
            "m_Material": {
              "fileID": 0
            },
            "m_IsTrigger": 1,
            "m_UsedByEffector": 1,
            "m_UsedByComposite": 0,
            "m_Offset": {
              "x": 0,
              "y": 0
            },
            "m_AutoTiling": 0,
            "m_Size": {
              "x": 1,
              "y": 1
            },
            "m_EdgeRadius": 0
          }
        },
        {
          "type": "BuoyancyEffector2D",
          "data": {
            "m_Enabled": 1,
            "m_UseColliderMask": 1,
            "m_ColliderMask": {
              "serializedVersion": 2,
              "m_Bits": 4294967039
            },
            "m_SurfaceLevel": 2,
            "m_Density": 2,
            "m_LinearDrag": 5,
            "m_AngularDrag": 5,
            "m_FlowAngle": 0,
            "m_FlowMagnitude": 0,
            "m_FlowVariation": 0
          }
        }
      ]
    },
    {
      "id": "67",
      "name": "Line",
      "active": 1,
      "layer": 0,
      "parent": "72",
      "position": {
        "x": -10,
        "y": 0,
        "z": 0
      },
      "scale": {
        "x": 20,
        "y": 0.15,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": [
        {
          "type": "MonoBehaviour",
          "data": {
            "lineLength": 20.0,
            "lineHieght": 0.0,
            "script": "Line"
          }
        }
      ]
    },
    {
      "id": "68",
      "name": "Background (1)",
      "active": 1,
      "layer": 0,
      "parent": "65",
      "position": {
        "x": -10.666667,
        "y": 3.7253e-08,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": [
        {
          "type": "SpriteRenderer",
          "data": {
            "sprite": "BackgroundT New",
            "color": {
              "r": 1,
              "g": 1,
              "b": 1,
              "a": 0.828
            },
            "order": -1,
            "flipX": 0,
            "flipY": 0
          }
        }
      ]
    },
    {
      "id": "69",
      "name": "SpawnPoint (3)",
      "active": 1,
      "layer": 0,
      "parent": "62",
      "position": {
        "x": -0.5,
        "y": -1.8,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 2,
      "components": []
    },
    {
      "id": "70",
      "name": "Waves",
      "active": 1,
      "layer": 0,
      "parent": "0",
      "position": {
        "x": 4.701429,
        "y": -1.8354784,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": [
        {
          "type": "Rigidbody2D",
          "data": {
            "serializedVersion": 4,
            "m_BodyType": 0,
            "m_Simulated": 1,
            "m_UseFullKinematicContacts": 0,
            "m_UseAutoMass": 0,
            "m_Mass": 1,
            "m_LinearDrag": 0,
            "m_AngularDrag": 0,
            "m_GravityScale": 0,
            "m_Material": {
              "fileID": 0
            },
            "m_Interpolate": 0,
            "m_SleepingMode": 1,
            "m_CollisionDetection": 0,
            "m_Constraints": 0
          }
        }
      ]
    },
    {
      "id": "71",
      "name": "TubeBack",
      "active": 1,
      "layer": 0,
      "parent": "61",
      "position": {
        "x": 1.1875,
        "y": 0,
        "z": 0
      },
      "scale": {
        "x": 0.625,
        "y": 0.5,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 2,
      "components": [
        {
          "type": "BoxCollider2D",
          "data": {
            "serializedVersion": 2,
            "m_Enabled": 1,
            "m_Density": 1,
            "m_Material": {
              "fileID": 6200000,
              "guid": "f91abe0b104a8e34b8a286fb341714fd",
              "type": 2
            },
            "m_IsTrigger": 0,
            "m_UsedByEffector": 0,
            "m_UsedByComposite": 0,
            "m_Offset": {
              "x": 0,
              "y": 0
            },
            "m_AutoTiling": 0,
            "m_Size": {
              "x": 1,
              "y": 1
            },
            "m_EdgeRadius": 0
          }
        }
      ]
    },
    {
      "id": "72",
      "name": "LineHolder",
      "active": 1,
      "layer": 0,
      "parent": "61",
      "position": {
        "x": -1.4910002,
        "y": 0.29999995,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": []
    },
    {
      "id": "73",
      "name": "Tube 2",
      "active": 1,
      "layer": 0,
      "parent": "0",
      "position": {
        "x": -1,
        "y": -2.25,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": [
        {
          "type": "SpriteRenderer",
          "data": {
            "sprite": "Tube1",
            "color": {
              "r": 0.16176468,
              "g": 1,
              "b": 0.20223129,
              "a": 1
            },
            "order": 0,
            "flipX": 0,
            "flipY": 0
          }
        },
        {
          "type": "BoxCollider2D",
          "data": {
            "serializedVersion": 2,
            "m_Enabled": 1,
            "m_Density": 1,
            "m_Material": {
              "fileID": 6200000,
              "guid": "f91abe0b104a8e34b8a286fb341714fd",
              "type": 2
            },
            "m_IsTrigger": 0,
            "m_UsedByEffector": 0,
            "m_UsedByComposite": 0,
            "m_Offset": {
              "x": 0,
              "y": -0.5
            },
            "m_AutoTiling": 0,
            "m_Size": {
              "x": 3,
              "y": 0.5
            },
            "m_EdgeRadius": 0
          }
        },
        {
          "type": "Rigidbody2D",
          "data": {
            "serializedVersion": 4,
            "m_BodyType": 0,
            "m_Simulated": 1,
            "m_UseFullKinematicContacts": 0,
            "m_UseAutoMass": 0,
            "m_Mass": 1,
            "m_LinearDrag": 0,
            "m_AngularDrag": 0,
            "m_GravityScale": 1.5,
            "m_Material": {
              "fileID": 0
            },
            "m_Interpolate": 0,
            "m_SleepingMode": 1,
            "m_CollisionDetection": 0,
            "m_Constraints": 4
          }
        },
        {
          "type": "MonoBehaviour",
          "data": {
            "Speed": 0.0,
            "ajustSpeed": 0,
            "script": "Tube"
          }
        },
        {
          "type": "MonoBehaviour",
          "data": {
            "wave": {
              "fileID": 1709254077376921,
              "guid": "c5a59492374f0e8479b8efbca7deea2f",
              "type": 2
            },
            "maxWaveHeight": 8.0,
            "script": "WaveManager"
          }
        }
      ]
    },
    {
      "id": "74",
      "name": "TopWater",
      "active": 1,
      "layer": 4,
      "parent": "0",
      "position": {
        "x": -4950,
        "y": -2.95,
        "z": 0
      },
      "scale": {
        "x": 10000,
        "y": 0.1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": [
        {
          "type": "SpriteRenderer",
          "data": {
            "sprite": "WaveFlat",
            "color": {
              "r": 0.11764707,
              "g": 0.3137255,
              "b": 0.76470596,
              "a": 1
            },
            "order": 0,
            "flipX": 0,
            "flipY": 0
          }
        }
      ]
    },
    {
      "id": "75",
      "name": "Background (4)",
      "active": 1,
      "layer": 0,
      "parent": "65",
      "position": {
        "x": 21.3332,
        "y": 0,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 3,
      "components": [
        {
          "type": "SpriteRenderer",
          "data": {
            "sprite": "BackgroundT New",
            "color": {
              "r": 1,
              "g": 1,
              "b": 1,
              "a": 0.828
            },
            "order": -1,
            "flipX": 0,
            "flipY": 0
          }
        }
      ]
    },
    {
      "id": "76",
      "name": "Main Camera",
      "active": 1,
      "layer": 0,
      "parent": "0",
      "position": {
        "x": 0,
        "y": -2,
        "z": -10
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": [
        {
          "type": "MonoBehaviour",
          "data": {
            "cameraHieght": -2.0,
            "xOffset": -2.5,
            "background": {
              "fileID": 65
            },
            "script": "CameraFollow"
          }
        }
      ]
    },
    {
      "id": "77",
      "name": "SpawnPoint (1)",
      "active": 1,
      "layer": 0,
      "parent": "62",
      "position": {
        "x": -1.5,
        "y": -1.8,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": []
    }
  ],
  "Main Menu": [
    {
      "id": "60",
      "name": "Pants",
      "active": 1,
      "layer": 0,
      "parent": "61",
      "position": {
        "x": 0.015500009,
        "y": -0.235,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 1,
      "components": [
        {
          "type": "SpriteRenderer",
          "data": {
            "sprite": "Pants",
            "color": {
              "r": 1,
              "g": 1,
              "b": 1,
              "a": 1
            },
            "order": 0,
            "flipX": 0,
            "flipY": 0
          }
        }
      ]
    },
    {
      "id": "61",
      "name": "Player",
      "active": 0,
      "layer": 0,
      "parent": "0",
      "position": {
        "x": 3.49,
        "y": -1.71,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": [
        {
          "type": "SpriteRenderer",
          "data": {
            "sprite": "Player",
            "color": {
              "r": 0.9191176,
              "g": 0.8054864,
              "b": 0.56093204,
              "a": 1
            },
            "order": 0,
            "flipX": 0,
            "flipY": 0
          }
        },
        {
          "type": "BoxCollider2D",
          "data": {
            "serializedVersion": 2,
            "m_Enabled": 1,
            "m_Density": 1,
            "m_Material": {
              "fileID": 6200000,
              "guid": "f91abe0b104a8e34b8a286fb341714fd",
              "type": 2
            },
            "m_IsTrigger": 0,
            "m_UsedByEffector": 0,
            "m_UsedByComposite": 0,
            "m_Offset": {
              "x": 0,
              "y": 0
            },
            "m_AutoTiling": 0,
            "m_Size": {
              "x": 0.3,
              "y": 1
            },
            "m_EdgeRadius": 0
          }
        },
        {
          "type": "Rigidbody2D",
          "data": {
            "serializedVersion": 4,
            "m_BodyType": 0,
            "m_Simulated": 1,
            "m_UseFullKinematicContacts": 0,
            "m_UseAutoMass": 0,
            "m_Mass": 1.1,
            "m_LinearDrag": 0.35,
            "m_AngularDrag": 0.05,
            "m_GravityScale": 0.5,
            "m_Material": {
              "fileID": 0
            },
            "m_Interpolate": 0,
            "m_SleepingMode": 1,
            "m_CollisionDetection": 0,
            "m_Constraints": 0
          }
        },
        {
          "type": "MonoBehaviour",
          "data": {
            "playerSpeed": 5.0,
            "id": 0,
            "playerInputKey": 119,
            "script": "Player"
          }
        }
      ]
    },
    {
      "id": "62",
      "name": "Scripts",
      "active": 1,
      "layer": 0,
      "parent": "0",
      "position": {
        "x": 0,
        "y": 0,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": [
        {
          "type": "MonoBehaviour",
          "data": {
            "playerHolder": {
              "fileID": 3
            },
            "playerMenuObj": {
              "fileID": 1709254077376921,
              "guid": "15fc0752a63c03342b74cc82aae04231",
              "type": 2
            },
            "colors": [
              {
                "r": 1.0,
                "g": 0.8823529481887817,
                "b": 0.22745098173618317,
                "a": 1.0
              },
              {
                "r": 1.0,
                "g": 0.24343471229076385,
                "b": 0.22745096683502197,
                "a": 1.0
              },
              {
                "r": 1.0,
                "g": 0.6590128540992737,
                "b": 0.22745096683502197,
                "a": 1.0
              },
              {
                "r": 0.7016362547874451,
                "g": 1.0,
                "b": 0.22745096683502197,
                "a": 1.0
              },
              {
                "r": 0.22745096683502197,
                "g": 1.0,
                "b": 0.23277884721755981,
                "a": 1.0
              },
              {
                "r": 0.22745096683502197,
                "g": 0.8721297383308411,
                "b": 1.0,
                "a": 1.0
              },
              {
                "r": 0.22745096683502197,
                "g": 0.36064910888671875,
                "b": 1.0,
                "a": 1.0
              },
              {
                "r": 0.8934416174888611,
                "g": 0.22745096683502197,
                "b": 1.0,
                "a": 1.0
              },
              {
                "r": 1.0,
                "g": 0.22745096683502197,
                "b": 0.5311427712440491,
                "a": 1.0
              },
              {
                "r": 0.6617647409439087,
                "g": 0.038927335292100906,
                "b": 0.15490390360355377,
                "a": 1.0
              }
            ],
            "script": "MainMenu"
          }
        },
        {
          "type": "MonoBehaviour",
          "data": {
            "SplashObj": {
              "fileID": 1709254077376921,
              "guid": "5fb60c90c17777a48aadf0fb4d92ef10",
              "type": 2
            },
            "script": "SplashManager"
          }
        },
        {
          "type": "MonoBehaviour",
          "data": {
            "sounds": {
              "fileID": 1709254077376921,
              "guid": "1d6d6c0ababe6f74b90ef8509f2794cc",
              "type": 2
            },
            "buttonSound": {
              "fileID": 0
            },
            "script": "SoundManager"
          }
        }
      ]
    },
    {
      "id": "63",
      "name": "TopWater",
      "active": 1,
      "layer": 4,
      "parent": "0",
      "position": {
        "x": -4950,
        "y": -2.95,
        "z": 0
      },
      "scale": {
        "x": 10000,
        "y": 0.1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": [
        {
          "type": "SpriteRenderer",
          "data": {
            "sprite": "WaveFlat",
            "color": {
              "r": 0.11764707,
              "g": 0.3137255,
              "b": 0.76470596,
              "a": 1
            },
            "order": 0,
            "flipX": 0,
            "flipY": 0
          }
        }
      ]
    },
    {
      "id": "64",
      "name": "Background",
      "active": 1,
      "layer": 0,
      "parent": "0",
      "position": {
        "x": 0,
        "y": 0,
        "z": 10
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": [
        {
          "type": "SpriteRenderer",
          "data": {
            "sprite": "BackgroundT New",
            "color": {
              "r": 1,
              "g": 1,
              "b": 1,
              "a": 0.828
            },
            "order": -1,
            "flipX": 0,
            "flipY": 0
          }
        }
      ]
    },
    {
      "id": "65",
      "name": "SplashParticle",
      "active": 0,
      "layer": 0,
      "parent": "0",
      "position": {
        "x": 0.29874828,
        "y": -1.2539423,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": -0.7071068,
        "y": 0,
        "z": 0,
        "w": 0.7071067
      },
      "order": 0,
      "components": []
    },
    {
      "id": "66",
      "name": "EventSystem",
      "active": 1,
      "layer": 0,
      "parent": "0",
      "position": {
        "x": 0,
        "y": 0,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": []
    },
    {
      "id": "67",
      "name": "TubeFront",
      "active": 1,
      "layer": 0,
      "parent": "77",
      "position": {
        "x": -1.25,
        "y": 0.25,
        "z": 0
      },
      "scale": {
        "x": 0.5,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 1,
      "components": [
        {
          "type": "BoxCollider2D",
          "data": {
            "serializedVersion": 2,
            "m_Enabled": 1,
            "m_Density": 1,
            "m_Material": {
              "fileID": 6200000,
              "guid": "f91abe0b104a8e34b8a286fb341714fd",
              "type": 2
            },
            "m_IsTrigger": 0,
            "m_UsedByEffector": 0,
            "m_UsedByComposite": 0,
            "m_Offset": {
              "x": 0,
              "y": 0
            },
            "m_AutoTiling": 0,
            "m_Size": {
              "x": 1,
              "y": 1
            },
            "m_EdgeRadius": 0
          }
        }
      ]
    },
    {
      "id": "68",
      "name": "Cloud",
      "active": 0,
      "layer": 0,
      "parent": "0",
      "position": {
        "x": -7.42,
        "y": 2.97,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": [
        {
          "type": "SpriteRenderer",
          "data": {
            "sprite": "WaveFlat",
            "color": {
              "r": 1,
              "g": 1,
              "b": 1,
              "a": 0.8666667
            },
            "order": -1,
            "flipX": 0,
            "flipY": 0
          }
        },
        {
          "type": "Rigidbody2D",
          "data": {
            "serializedVersion": 4,
            "m_BodyType": 0,
            "m_Simulated": 1,
            "m_UseFullKinematicContacts": 0,
            "m_UseAutoMass": 0,
            "m_Mass": 0.1,
            "m_LinearDrag": 0,
            "m_AngularDrag": 0.05,
            "m_GravityScale": 0,
            "m_Material": {
              "fileID": 0
            },
            "m_Interpolate": 0,
            "m_SleepingMode": 1,
            "m_CollisionDetection": 0,
            "m_Constraints": 0
          }
        }
      ]
    },
    {
      "id": "69",
      "name": "WaveFlat",
      "active": 1,
      "layer": 4,
      "parent": "0",
      "position": {
        "x": -4950,
        "y": -5,
        "z": 0
      },
      "scale": {
        "x": 10000,
        "y": 4,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": [
        {
          "type": "SpriteRenderer",
          "data": {
            "sprite": "WaveFlat",
            "color": {
              "r": 0.11764707,
              "g": 0.3137255,
              "b": 0.76470596,
              "a": 1
            },
            "order": 0,
            "flipX": 0,
            "flipY": 0
          }
        },
        {
          "type": "BoxCollider2D",
          "data": {
            "serializedVersion": 2,
            "m_Enabled": 1,
            "m_Density": 1,
            "m_Material": {
              "fileID": 0
            },
            "m_IsTrigger": 1,
            "m_UsedByEffector": 1,
            "m_UsedByComposite": 0,
            "m_Offset": {
              "x": 0,
              "y": 0
            },
            "m_AutoTiling": 0,
            "m_Size": {
              "x": 1,
              "y": 1
            },
            "m_EdgeRadius": 0
          }
        },
        {
          "type": "BuoyancyEffector2D",
          "data": {
            "m_Enabled": 1,
            "m_UseColliderMask": 1,
            "m_ColliderMask": {
              "serializedVersion": 2,
              "m_Bits": 4294967039
            },
            "m_SurfaceLevel": 2,
            "m_Density": 2,
            "m_LinearDrag": 5,
            "m_AngularDrag": 5,
            "m_FlowAngle": 0,
            "m_FlowMagnitude": 0,
            "m_FlowVariation": 0
          }
        }
      ]
    },
    {
      "id": "70",
      "name": "Background (2)",
      "active": 1,
      "layer": 0,
      "parent": "64",
      "position": {
        "x": -21.3332,
        "y": 0,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 1,
      "components": [
        {
          "type": "SpriteRenderer",
          "data": {
            "sprite": "BackgroundT New",
            "color": {
              "r": 1,
              "g": 1,
              "b": 1,
              "a": 0.828
            },
            "order": -1,
            "flipX": 0,
            "flipY": 0
          }
        }
      ]
    },
    {
      "id": "71",
      "name": "Waves",
      "active": 1,
      "layer": 0,
      "parent": "0",
      "position": {
        "x": 4.701429,
        "y": -1.8354784,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": [
        {
          "type": "Rigidbody2D",
          "data": {
            "serializedVersion": 4,
            "m_BodyType": 0,
            "m_Simulated": 1,
            "m_UseFullKinematicContacts": 0,
            "m_UseAutoMass": 0,
            "m_Mass": 1,
            "m_LinearDrag": 0,
            "m_AngularDrag": 0,
            "m_GravityScale": 0,
            "m_Material": {
              "fileID": 0
            },
            "m_Interpolate": 0,
            "m_SleepingMode": 1,
            "m_CollisionDetection": 0,
            "m_Constraints": 0
          }
        }
      ]
    },
    {
      "id": "72",
      "name": "Background (3)",
      "active": 1,
      "layer": 0,
      "parent": "64",
      "position": {
        "x": 10.666667,
        "y": 0,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 2,
      "components": [
        {
          "type": "SpriteRenderer",
          "data": {
            "sprite": "BackgroundT New",
            "color": {
              "r": 1,
              "g": 1,
              "b": 1,
              "a": 0.828
            },
            "order": -1,
            "flipX": 0,
            "flipY": 0
          }
        }
      ]
    },
    {
      "id": "73",
      "name": "Background (4)",
      "active": 1,
      "layer": 0,
      "parent": "64",
      "position": {
        "x": 21.3332,
        "y": 0,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 3,
      "components": [
        {
          "type": "SpriteRenderer",
          "data": {
            "sprite": "BackgroundT New",
            "color": {
              "r": 1,
              "g": 1,
              "b": 1,
              "a": 0.828
            },
            "order": -1,
            "flipX": 0,
            "flipY": 0
          }
        }
      ]
    },
    {
      "id": "74",
      "name": "Background (1)",
      "active": 1,
      "layer": 0,
      "parent": "64",
      "position": {
        "x": -10.666667,
        "y": 3.7253e-08,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": [
        {
          "type": "SpriteRenderer",
          "data": {
            "sprite": "BackgroundT New",
            "color": {
              "r": 1,
              "g": 1,
              "b": 1,
              "a": 0.828
            },
            "order": -1,
            "flipX": 0,
            "flipY": 0
          }
        }
      ]
    },
    {
      "id": "75",
      "name": "Line",
      "active": 1,
      "layer": 0,
      "parent": "81",
      "position": {
        "x": -10,
        "y": 0,
        "z": 0
      },
      "scale": {
        "x": 20,
        "y": 0.15,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": [
        {
          "type": "MonoBehaviour",
          "data": {
            "lineLength": 20.0,
            "lineHieght": 0.0,
            "script": "Line"
          }
        }
      ]
    },
    {
      "id": "76",
      "name": "Drone",
      "active": 1,
      "layer": 0,
      "parent": "0",
      "position": {
        "x": -2.378,
        "y": 0.186,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": [
        {
          "type": "SpriteRenderer",
          "data": {
            "sprite": "Drone",
            "color": {
              "r": 1,
              "g": 1,
              "b": 1,
              "a": 1
            },
            "order": 0,
            "flipX": 0,
            "flipY": 0
          }
        },
        {
          "type": "BoxCollider2D",
          "data": {
            "serializedVersion": 2,
            "m_Enabled": 1,
            "m_Density": 1,
            "m_Material": {
              "fileID": 6200000,
              "guid": "f91abe0b104a8e34b8a286fb341714fd",
              "type": 2
            },
            "m_IsTrigger": 0,
            "m_UsedByEffector": 0,
            "m_UsedByComposite": 0,
            "m_Offset": {
              "x": 0,
              "y": -0.2
            },
            "m_AutoTiling": 0,
            "m_Size": {
              "x": 1.3333334,
              "y": 0.8
            },
            "m_EdgeRadius": 0
          }
        },
        {
          "type": "Rigidbody2D",
          "data": {
            "serializedVersion": 4,
            "m_BodyType": 0,
            "m_Simulated": 1,
            "m_UseFullKinematicContacts": 0,
            "m_UseAutoMass": 0,
            "m_Mass": 5,
            "m_LinearDrag": 0,
            "m_AngularDrag": 0.05,
            "m_GravityScale": 0,
            "m_Material": {
              "fileID": 0
            },
            "m_Interpolate": 0,
            "m_SleepingMode": 1,
            "m_CollisionDetection": 0,
            "m_Constraints": 0
          }
        }
      ]
    },
    {
      "id": "77",
      "name": "Tube",
      "active": 1,
      "layer": 0,
      "parent": "0",
      "position": {
        "x": 4,
        "y": -2.25,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": [
        {
          "type": "SpriteRenderer",
          "data": {
            "sprite": "Tube1",
            "color": {
              "r": 1,
              "g": 0.16176468,
              "b": 0.16176468,
              "a": 1
            },
            "order": 0,
            "flipX": 0,
            "flipY": 0
          }
        },
        {
          "type": "BoxCollider2D",
          "data": {
            "serializedVersion": 2,
            "m_Enabled": 1,
            "m_Density": 1,
            "m_Material": {
              "fileID": 6200000,
              "guid": "f91abe0b104a8e34b8a286fb341714fd",
              "type": 2
            },
            "m_IsTrigger": 0,
            "m_UsedByEffector": 0,
            "m_UsedByComposite": 0,
            "m_Offset": {
              "x": 0,
              "y": -0.5
            },
            "m_AutoTiling": 0,
            "m_Size": {
              "x": 3,
              "y": 0.5
            },
            "m_EdgeRadius": 0
          }
        },
        {
          "type": "Rigidbody2D",
          "data": {
            "serializedVersion": 4,
            "m_BodyType": 0,
            "m_Simulated": 1,
            "m_UseFullKinematicContacts": 0,
            "m_UseAutoMass": 0,
            "m_Mass": 1,
            "m_LinearDrag": 0,
            "m_AngularDrag": 0,
            "m_GravityScale": 1.5,
            "m_Material": {
              "fileID": 0
            },
            "m_Interpolate": 0,
            "m_SleepingMode": 1,
            "m_CollisionDetection": 0,
            "m_Constraints": 4
          }
        },
        {
          "type": "MonoBehaviour",
          "data": {
            "Speed": 4.0,
            "ajustSpeed": 0,
            "script": "Tube"
          }
        },
        {
          "type": "MonoBehaviour",
          "data": {
            "wave": {
              "fileID": 1709254077376921,
              "guid": "c5a59492374f0e8479b8efbca7deea2f",
              "type": 2
            },
            "maxWaveHeight": 8.0,
            "script": "MenuWave"
          }
        }
      ]
    },
    {
      "id": "78",
      "name": "Main Camera",
      "active": 1,
      "layer": 0,
      "parent": "0",
      "position": {
        "x": 0,
        "y": -1,
        "z": -10
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": [
        {
          "type": "MonoBehaviour",
          "data": {
            "cameraHieght": -1.0,
            "background": {
              "fileID": 64
            },
            "backgroundLerp": 1.25,
            "script": "MenuCamera"
          }
        }
      ]
    },
    {
      "id": "79",
      "name": "Arm",
      "active": 1,
      "layer": 0,
      "parent": "61",
      "position": {
        "x": 0,
        "y": 0,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": [
        {
          "type": "SpriteRenderer",
          "data": {
            "sprite": "Arm",
            "color": {
              "r": 0.91764706,
              "g": 0.8039216,
              "b": 0.56078434,
              "a": 1
            },
            "order": 1,
            "flipX": 0,
            "flipY": 0
          }
        },
        {
          "type": "Rigidbody2D",
          "data": {
            "serializedVersion": 4,
            "m_BodyType": 0,
            "m_Simulated": 1,
            "m_UseFullKinematicContacts": 0,
            "m_UseAutoMass": 0,
            "m_Mass": 0.1,
            "m_LinearDrag": 0,
            "m_AngularDrag": 0.05,
            "m_GravityScale": 1,
            "m_Material": {
              "fileID": 0
            },
            "m_Interpolate": 0,
            "m_SleepingMode": 1,
            "m_CollisionDetection": 0,
            "m_Constraints": 0
          }
        },
        {
          "type": "HingeJoint2D",
          "data": {
            "serializedVersion": 4,
            "m_Enabled": 1,
            "m_EnableCollision": 0,
            "m_ConnectedRigidBody": {
              "fileID": 85
            },
            "m_BreakForce": "Infinity",
            "m_BreakTorque": "Infinity",
            "m_AutoConfigureConnectedAnchor": 0,
            "m_Anchor": {
              "x": 0,
              "y": 0.15
            },
            "m_ConnectedAnchor": {
              "x": 0,
              "y": 0.15
            },
            "m_UseMotor": 0,
            "m_Motor": {
              "m_MotorSpeed": 0,
              "m_MaximumMotorForce": 10000
            },
            "m_UseLimits": 0,
            "m_AngleLimits": {
              "m_LowerAngle": 0,
              "m_UpperAngle": 359
            }
          }
        }
      ]
    },
    {
      "id": "80",
      "name": "TubeBack",
      "active": 1,
      "layer": 0,
      "parent": "77",
      "position": {
        "x": 1.1875,
        "y": 0,
        "z": 0
      },
      "scale": {
        "x": 0.625,
        "y": 0.5,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 2,
      "components": [
        {
          "type": "BoxCollider2D",
          "data": {
            "serializedVersion": 2,
            "m_Enabled": 1,
            "m_Density": 1,
            "m_Material": {
              "fileID": 6200000,
              "guid": "f91abe0b104a8e34b8a286fb341714fd",
              "type": 2
            },
            "m_IsTrigger": 0,
            "m_UsedByEffector": 0,
            "m_UsedByComposite": 0,
            "m_Offset": {
              "x": 0,
              "y": 0
            },
            "m_AutoTiling": 0,
            "m_Size": {
              "x": 1,
              "y": 1
            },
            "m_EdgeRadius": 0
          }
        }
      ]
    },
    {
      "id": "81",
      "name": "LineHolder",
      "active": 1,
      "layer": 0,
      "parent": "77",
      "position": {
        "x": -1.4910002,
        "y": 0.29999995,
        "z": 0
      },
      "scale": {
        "x": 1,
        "y": 1,
        "z": 1
      },
      "rotation": {
        "x": 0,
        "y": 0,
        "z": 0,
        "w": 1
      },
      "order": 0,
      "components": []
    }
  ]
};
