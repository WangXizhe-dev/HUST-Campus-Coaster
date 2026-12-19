Tex skyCube(int size,bool mips){
 auto d=[MTLTextureDescriptor textureCubeDescriptorWithPixelFormat:HDR size:size mipmapped:mips];
 d.storageMode=MTLStorageModePrivate;d.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead;
 Tex q=[device newTextureWithDescriptor:d];check(q);return q;
}
void surroundings(Cmd cmd){
 Uniform saved=uni;
 V center=get(uni.eye.p)+get(uni.eye.f)*2.65f;
 V forward[]={X,-X,Y,-Y,Z,-Z},hor[]={-Z,Z,X,X,X,-X},up[]={Y,Y,-Z,Z,Y,Y};
 uni.sample.x=uni.sample.y=0.f;
 for(int face=0;face<6;face++)@autoreleasepool{
  uni.view={f4(center,.19),f4(hor[face],1),f4(up[face],1),f4(forward[face],1.25)};
  auto&o=dl[5];o.prepare(uni.view,6);
  auto d=[MTLRenderPassDescriptor renderPassDescriptor];
  d.colorAttachments[0].texture=probe;d.colorAttachments[0].slice=face;
  d.colorAttachments[0].loadAction=MTLLoadActionDontCare;d.colorAttachments[0].storeAction=MTLStoreActionStore;
  d.depthAttachment.texture=probeDepth;d.depthAttachment.loadAction=MTLLoadActionClear;
  d.depthAttachment.storeAction=MTLStoreActionDontCare;d.depthAttachment.clearDepth=0;
  Enc e=[cmd renderCommandEncoderWithDescriptor:d];setGraphics(e);
  for(int i=0;i<3;i++)[e setFragmentTexture:sd[i] atIndex:i+3];
  [e setFragmentTexture:skyMask atIndex:6];[e setFragmentTexture:idleCube atIndex:8];
  [e setDepthStencilState:dsky];[e setRenderPipelineState:pSky];[e drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
  [e setDepthStencilState:dnear];
  o.draw(e,o.solid,pFast);o.draw(e,o.cut,pFastClip);o.draw(e,o.liquid,pFast);
  [e endEncoding];
 }
 auto bl=[cmd blitCommandEncoder];[bl generateMipmapsForTexture:probe];[bl endEncoding];
 uni=saved;
}
