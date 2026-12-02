// Canonical Planck metres. Local x distributes bodies inside the useful boat surface.
export function boatSpawn(game,index,count=game.setup.count,center=false){
 const tube=game.tubes[index%game.tubes.length], body=tube.entity.body;
 const rank=Math.floor(index/game.tubes.length), per=Math.ceil(count/game.tubes.length);
 return body.getWorldPoint({x:center?0:((rank%4)-(Math.min(4,per)-1)/2)*.6,y:.9+Math.floor(rank/4)*1.4});
}
