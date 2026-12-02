import { ORIGINAL as O } from '../config/original-values.js';
import { areaCentroid, clipBelow, fixturePolygon, overlaps } from './polygon.js';
export class PhysicsWorld {
  constructor() {
    this.api = globalThis.planck;
    const settings = this.api.internal.Settings;
    settings.maxTranslation = O.maxTranslationSpeed * O.fixedStep;
    settings.maxTranslationSquared = settings.maxTranslation ** 2;
    settings.maxRotation = O.maxRotationSpeed * Math.PI / 180 * O.fixedStep;
    settings.maxRotationSquared = settings.maxRotation ** 2;
    this.steps = 0; this.world = this.api.World(O.gravity); this.fluids = new Map(); this.entered = [];
    this.world.on('begin-contact', contact => this.entered.push(contact));
  }
  addFluid(fixture, effector) { this.fluids.set(fixture, effector); }
  removeBody(body) {
    for (let f = body.getFixtureList(); f; f = f.getNext()) this.fluids.delete(f);
    this.world.destroyBody(body);
  }
  applyBuoyancy() {
    if (this.steps === 0) return; // Unity establishes the scene's contacts first.
    for (const [sensor, fluid] of this.fluids) {
      const waterPolygon = fixturePolygon(sensor);
      for (let body = this.world.getBodyList(); body; body = body.getNext()) {
        if (body.getType() !== 'dynamic' || body.getUserData()?.entity?.lifecycle?.phase === 'sinking') continue;
        for (let target = body.getFixtureList(); target; target = target.getNext()) {
          const layer = target.getUserData()?.layer || 0;
          if (!(fluid.mask & (1 << layer))) continue;
          const skin = sensor.getShape().m_radius + (target.getShape().getType() === 'circle' ? 0 : target.getShape().m_radius);
          if (!overlaps(fixturePolygon(target), waterPolygon, skin)) continue;
      // The sensor gates the effect. The surface is a scaled world-y offset;
      // it is NOT the visible water edge (Unity 5.6 BuoyancyEffector2D).
      // Unity buoyancy includes the target Rigidbody2D gravityScale.
      const sub = areaCentroid(clipBelow(fixturePolygon(target), fluid.surface));
      if (sub.area < 1e-8) continue;
      const center = sub.center, velocity = body.getLinearVelocityFromWorldPoint(center);
      const mass = body.getMass(), inertia = body.getInertia();
      body.applyForce(this.api.Vec2(-fluid.drag * sub.area * velocity.x,
        -O.gravity.y * body.getGravityScale() * fluid.density * sub.area - fluid.drag * sub.area * velocity.y), center, true);
      if (mass) body.applyTorque(-fluid.angularDrag * sub.area * inertia / mass * body.getAngularVelocity(), true);
        }
      }
    }
  }
  step(dt) { this.world.step(dt, O.velocityIterations, O.positionIterations); this.steps++; }
  waterContacts(body) {
    const water = [];
    for (let edge = body.getContactList(); edge; edge = edge.next) {
      const c = edge.contact;
      if (c.isTouching() && (this.fluids.has(c.getFixtureA()) || this.fluids.has(c.getFixtureB()))) water.push(c);
    }
    return water;
  }
}
