// Lossless physical and visual values from recovered serialized prefabs.
export const PREFABS = {
  "Beach Ball": [
    {
      "id": "4730242686860875",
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
    }
  ],
  "CicleTube": [
    {
      "id": "4618682377417806",
      "name": "CicleTube",
      "active": 1,
      "layer": 0,
      "parent": "0",
      "position": {
        "x": -3.5975866,
        "y": -2.425,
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
            "sprite": "CicleTube",
            "color": {
              "r": 1,
              "g": 0.2205882,
              "b": 0.2205882,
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
            "m_IsTrigger": 0,
            "m_UsedByEffector": 0,
            "m_UsedByComposite": 0,
            "m_Offset": {
              "x": 0,
              "y": -0.1
            },
            "m_AutoTiling": 0,
            "m_Size": {
              "x": 1,
              "y": 0.1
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
            "m_Mass": 0.05,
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
        }
      ]
    },
    {
      "id": "4243736805655561",
      "name": "Walls",
      "active": 1,
      "layer": 0,
      "parent": "4618682377417806",
      "position": {
        "x": -0.451,
        "y": -0.078,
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
          "type": "BoxCollider2D",
          "data": {
            "serializedVersion": 2,
            "m_Enabled": 1,
            "m_Density": 1,
            "m_Material": {
              "fileID": 0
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
              "x": 0.1,
              "y": 0.4
            },
            "m_EdgeRadius": 0
          }
        }
      ]
    },
    {
      "id": "4587765826080250",
      "name": "Walls (1)",
      "active": 1,
      "layer": 0,
      "parent": "4618682377417806",
      "position": {
        "x": 0.4510002,
        "y": -0.07800007,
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
          "type": "BoxCollider2D",
          "data": {
            "serializedVersion": 2,
            "m_Enabled": 1,
            "m_Density": 1,
            "m_Material": {
              "fileID": 0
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
              "x": 0.1,
              "y": 0.4
            },
            "m_EdgeRadius": 0
          }
        }
      ]
    }
  ],
  "Drone": [
    {
      "id": "4730242686860875",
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
    }
  ],
  "Player": [
    {
      "id": "4884547391421755",
      "name": "Player",
      "active": 1,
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
      "id": "4709867586078768",
      "name": "Arm",
      "active": 1,
      "layer": 0,
      "parent": "4884547391421755",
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
              "fileID": 50061268324235159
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
      "id": "4025901758691103",
      "name": "Pants",
      "active": 1,
      "layer": 0,
      "parent": "4884547391421755",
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
    }
  ],
  "PlayerEdit": [],
  "PlayerObj": [],
  "Shark": [
    {
      "id": "4730242686860875",
      "name": "Shark",
      "active": 1,
      "layer": 8,
      "parent": "0",
      "position": {
        "x": -0.15,
        "y": -2.04,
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
        "z": 0.7071068,
        "w": 0.7071067
      },
      "order": 0,
      "components": [
        {
          "type": "SpriteRenderer",
          "data": {
            "sprite": "Shark",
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
              "fileID": 0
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
              "x": 3,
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
            "m_Mass": 3.5,
            "m_LinearDrag": 0.6,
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
    }
  ],
  "Sounds": [
    {
      "id": "4724804207875695",
      "name": "Sounds",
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
      "id": "4703437598541787",
      "name": "ButtonSound",
      "active": 1,
      "layer": 0,
      "parent": "4724804207875695",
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
    }
  ],
  "SplashParticle": [
    {
      "id": "4730242686860875",
      "name": "SplashParticle",
      "active": 1,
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
    }
  ],
  "Swimer": [
    {
      "id": "4618682377417806",
      "name": "Swimer",
      "active": 1,
      "layer": 0,
      "parent": "0",
      "position": {
        "x": 0.971,
        "y": -2.772,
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
        "z": -0.7071068,
        "w": 0.7071067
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
            "m_Mass": 0.2,
            "m_LinearDrag": 0.35,
            "m_AngularDrag": 0.05,
            "m_GravityScale": 0.5,
            "m_Material": {
              "fileID": 0
            },
            "m_Interpolate": 0,
            "m_SleepingMode": 1,
            "m_CollisionDetection": 0,
            "m_Constraints": 4
          }
        }
      ]
    },
    {
      "id": "4243736805655561",
      "name": "Arm",
      "active": 1,
      "layer": 0,
      "parent": "4618682377417806",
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
              "fileID": 50099118695303065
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
      "id": "4044625135789424",
      "name": "Pants",
      "active": 1,
      "layer": 0,
      "parent": "4618682377417806",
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
              "r": 0.18940169,
              "g": 0.75,
              "b": 0.14338236,
              "a": 1
            },
            "order": 0,
            "flipX": 0,
            "flipY": 0
          }
        }
      ]
    }
  ],
  "Wave": [
    {
      "id": "4730242686860875",
      "name": "Wave",
      "active": 1,
      "layer": 4,
      "parent": "0",
      "position": {
        "x": -7.54,
        "y": -2.5,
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
            "sprite": "Wave",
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
          "type": "PolygonCollider2D",
          "data": {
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
            "m_Points": {
              "m_Paths": [
                [
                  {
                    "x": -0.082093954,
                    "y": -0.1806171
                  },
                  {
                    "x": -0.5,
                    "y": -0.5
                  },
                  {
                    "x": 0.5,
                    "y": -0.5
                  },
                  {
                    "x": 0.11746383,
                    "y": -0.18061697
                  }
                ]
              ]
            }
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
            "m_SurfaceLevel": 0.4,
            "m_Density": 6,
            "m_LinearDrag": 5,
            "m_AngularDrag": 5,
            "m_FlowAngle": 0,
            "m_FlowMagnitude": 0,
            "m_FlowVariation": 0
          }
        }
      ]
    }
  ]
};
