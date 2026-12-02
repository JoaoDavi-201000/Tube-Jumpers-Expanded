import { rotate, vec } from '../core/math.js';
const component = (node, type) => node.components.find(c => c.type === type)?.data;
export function descendants(nodes, root) {
  const ids = new Set([root.id]); let changed = true;
  while (changed) { changed = false; for (const n of nodes) if (ids.has(n.parent) && !ids.has(n.id)) { ids.add(n.id); changed = true; } }
  return nodes.filter(n => ids.has(n.id));
}
export function makeEntity(physics, nodes, options = {}) {
  const api = physics.api, map = new Map(nodes.map(n => [n.id, n]));
  const root = nodes.find(n => !map.has(n.parent));
  const transforms = new Map();
  function transform(n) {
    if (transforms.has(n.id)) return transforms.get(n.id);
    const q = n.rotation, angle = 2 * Math.atan2(q.z, q.w);
    let t = { x: n.position.x, y: n.position.y, sx: n.scale.x, sy: n.scale.y, angle };
    if (map.has(n.parent)) {
      const p = transform(map.get(n.parent)), off = rotate(vec(t.x * p.sx, t.y * p.sy), p.angle);
      t = { x: p.x + off.x, y: p.y + off.y, sx: p.sx * t.sx, sy: p.sy * t.sy, angle: p.angle + t.angle };
    } else if (options.position) { t.x = options.position.x; t.y = options.position.y; }
    transforms.set(n.id, t); return t;
  }
  const bodies = new Map(), sprites = [], joints = [], fixtures = [], entity = { root, bodies, sprites, joints, fixtures, kind: options.kind || root.name, layer: root.layer, nodes, dead: false };
  for (const n of nodes) {
    const rb = component(n, 'Rigidbody2D'); if (!rb) continue;
    const t = transform(n), body = physics.world.createBody({ type: rb.m_BodyType === 0 ? 'dynamic' : rb.m_BodyType === 1 ? 'kinematic' : 'static', position: api.Vec2(t.x, t.y), angle: t.angle, linearDamping: rb.m_LinearDrag, angularDamping: rb.m_AngularDrag, gravityScale: rb.m_GravityScale, fixedRotation: !!(rb.m_Constraints & 4), allowSleep: rb.m_SleepingMode !== 0, awake: true });
    body.setUserData({ entity, node: n }); bodies.set(n.id, body);
  }
  const owner = n => bodies.get(n.id) || (map.has(n.parent) ? owner(map.get(n.parent)) : null);
  const bodyNode = b => b.getUserData().node;
  for (const n of nodes) {
    const t = transform(n), body = owner(n);
    if (!body) continue;
    const bt = transform(bodyNode(body)), offset = rotate(vec(t.x - bt.x, t.y - bt.y), -bt.angle);
    for (const c of n.components) {
      const d = c.data; let shape;
      if (c.type === 'BoxCollider2D') {
        const center = rotate(vec(d.m_Offset.x * t.sx, d.m_Offset.y * t.sy), t.angle - bt.angle);
        shape = api.Box(d.m_Size.x * Math.abs(t.sx) / 2, d.m_Size.y * Math.abs(t.sy) / 2, api.Vec2(offset.x + center.x, offset.y + center.y), t.angle - bt.angle);
      }
      if (c.type === 'CircleCollider2D') shape = api.Circle(api.Vec2(offset.x + d.m_Offset.x * t.sx, offset.y + d.m_Offset.y * t.sy), d.m_Radius * Math.max(Math.abs(t.sx), Math.abs(t.sy)));
      if (c.type === 'PolygonCollider2D') shape = api.Polygon(d.m_Points.m_Paths[0].map(p => { const v = rotate(vec(p.x * t.sx, p.y * t.sy), t.angle - bt.angle); return api.Vec2(offset.x + v.x, offset.y + v.y); }));
      if (shape && d.m_Enabled) {
        const material = !!d.m_Material?.guid;
        const f = body.createFixture(shape, { density: d.m_Density || 1, friction: material ? 0 : 0.4, restitution: material ? 0.5 : 0, isSensor: !!d.m_IsTrigger });
        f.setUserData({ entity, node: n, layer: n.layer }); fixtures.push(f);
      }
      if (c.type === 'SpriteRenderer') sprites.push({ body, local: offset, angle: t.angle - bt.angle, scale: vec(t.sx, t.sy), ...d });
    }
  }
  for (const [id, body] of bodies) {
    const n = map.get(id), rb = component(n, 'Rigidbody2D'), md = { mass: 0, center: api.Vec2(), I: 0 };
    body.getMassData(md);
    const ratio = md.mass ? rb.m_Mass / md.mass : 1;
    body.setMassData({ mass: rb.m_Mass, center: md.center, I: md.I ? md.I * ratio : (rb.m_Constraints & 4 ? 0 : 1) });
  }
  for (const n of nodes) {
    const d = component(n, 'HingeJoint2D'); if (!d || !d.m_Enabled) continue;
    const body = bodies.get(n.id), connected = nodes.find(node => node.components.some(c => c.type === 'Rigidbody2D') && n !== node);
    if (!body || !connected) continue;
    joints.push(physics.world.createJoint(api.RevoluteJoint({ collideConnected: !!d.m_EnableCollision,
      localAnchorA: api.Vec2(d.m_Anchor.x, d.m_Anchor.y), localAnchorB: api.Vec2(d.m_ConnectedAnchor.x, d.m_ConnectedAnchor.y), enableLimit: !!d.m_UseLimits, lowerAngle: d.m_AngleLimits.m_LowerAngle * Math.PI / 180, upperAngle: d.m_AngleLimits.m_UpperAngle * Math.PI / 180, enableMotor: !!d.m_UseMotor, motorSpeed: d.m_Motor.m_MotorSpeed * Math.PI / 180, maxMotorTorque: d.m_Motor.m_MaximumMotorForce }, body, bodies.get(connected.id))));
  }
  entity.body = bodies.get(root.id); entity.script = root.components.find(c => c.type === 'MonoBehaviour' && c.data.script === 'Tube')?.data;
  entity.destroy = () => { if (entity.destroyed) return; for (const b of bodies.values()) physics.removeBody(b); entity.destroyed = true; };
  return entity;
}
