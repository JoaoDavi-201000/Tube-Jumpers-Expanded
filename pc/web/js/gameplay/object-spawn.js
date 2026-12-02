import {fastPace,FAST_RULES} from './fast-mode.js';
import { ORIGINAL as O } from '../config/original-values.js';
import { PREFABS } from '../data/prefabs.js';
import { makeEntity } from '../physics/factory.js';
import { curves, spawnInterval } from './world-difficulty.js';
export function generatePosition(item, tubeX, rng) {
  let x = item.setPos.x;
  if (x === 0) x = item.randomPosX.x === 0 && item.randomPosX.y === 0 ? rng.float(20, 40) : rng.float(item.randomPosX.x, item.randomPosX.y);
  const y = item.setPos.y === 0 ? rng.float(item.randomPosY.x, item.randomPosY.y) : item.setPos.y;
  // minY is serialized but unused by the original function.
  return { x: tubeX - x, y };
}
export class ObjectSpawner {
  constructor(game, tube) { this.game = game; this.tube = tube; this.timer = 0; this.wait = game.mode==='fast'?2.8:5;this.nextIndex=game.rng.int(0,O.spawnObjects.length); }
  plannedKind(){return O.spawnObjects[this.nextIndex].obj;}
  update(dt) { this.timer += dt; if (this.timer > this.wait && this.game.entities.filter(e=>e.lifecycle&&!e.player).length < curves(this.game.difficulty).maxObjects) this.create(); }
  create(selectedIndex) {
    const g = this.game, index = selectedIndex === undefined ? this.nextIndex : selectedIndex;
    const item = O.spawnObjects[index], position = generatePosition(item, this.tube.entity.body.getPosition().x, g.rng);
    const entity = makeEntity(g.physics, PREFABS[item.obj], { position, kind: item.obj });
    if (item.startVelocity.x !== 0 || item.startVelocity.y !== 0) entity.body.setLinearVelocity(item.startVelocity);
    g.lifecycle.register(entity); g.entities.push(entity);
    this.timer = 0; this.wait = Math.max(g.mode==='fast'?FAST_RULES.minObjectGap:0,spawnInterval(g.rng,g.difficulty)/(g.mode==='fast'?fastPace(g.difficulty):1));this.nextIndex=g.rng.int(0,O.spawnObjects.length);
    g.events.push({ type: 'object', time: g.time, index, kind: item.obj, position, nextWait: this.wait });
    const type = item.obj === 'Shark' ? 'shark_spawned' : item.obj === 'Drone' ? 'drone_spawned' : ['Beach Ball','CicleTube'].includes(item.obj) ? 'ball_spawned' : 'hazard_spawned';
    g.events.push({ type, object: entity.lifecycle.id, time:g.time });
    return entity;
  }
}
