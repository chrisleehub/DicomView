#include <gdcmAnonymizer.h>
#include <gdcmGlobal.h>
#include <gdcmStringFilter.h>
#include <gdcmSequenceOfItems.h>
#include <gdcmExplicitDataElement.h>
#include <gdcmSwapper.h>
#include <gdcmDataSetHelper.h>
#include <gdcmUIDGenerator.h>
#include <gdcmAttribute.h>
#include <gdcmDummyValueGenerator.h>
#include <gdcmDicts.h>
#include <gdcmType.h>
#include <gdcmDefs.h>
#include <gdcmEvent.h>
#include <gdcmAnonymizeEvent.h>

#include "gdcmanonymizerdicomviewer.h"

namespace gdcm
{




static Tag BasicApplicationLevelConfidentialityProfileAttributes[] = {

                                                Tag(0x0008, 0x0014),
                                                Tag(0x0008, 0x0018),
                                                Tag(0x0008, 0x0050),
                                                Tag(0x0008, 0x0080),
                                                Tag(0x0008, 0x0081),
                                                Tag(0x0008, 0x0090),
                                                Tag(0x0008, 0x0092),
                                                Tag(0x0008, 0x0094),
                                                Tag(0x0008, 0x1010),
                                                Tag(0x0008, 0x1030),
                                                Tag(0x0008, 0x103E),
                                                Tag(0x0008, 0x1040),
                                                Tag(0x0008, 0x1048),
                                                Tag(0x0008, 0x1050),
                                                Tag(0x0008, 0x1060),
                                                Tag(0x0008, 0x1070),
                                                Tag(0x0008, 0x1080),
                                                Tag(0x0008, 0x1155),
                                                Tag(0x0008, 0x2111),
                                                Tag(0x0010, 0x0010),
                                                Tag(0x0010, 0x0020),
                                                Tag(0x0010, 0x0030),
                                                Tag(0x0010, 0x0032),
                                                Tag(0x0010, 0x0040),
                                                Tag(0x0010, 0x1000),
                                                Tag(0x0010, 0x1001),
                                                Tag(0x0010, 0x1010),
                                                Tag(0x0010, 0x1020),
                                                Tag(0x0010, 0x1030),
                                                Tag(0x0010, 0x1090),
                                                Tag(0x0010, 0x2160),
                                                Tag(0x0010, 0x2180),
                                                Tag(0x0010, 0x21B0),
                                                Tag(0x0010, 0x4000),
                                                Tag(0x0018, 0x1000),
                                                Tag(0x0018, 0x1030),
                                                Tag(0x0020, 0x000D),
                                                Tag(0x0020, 0x000E),
                                                Tag(0x0020, 0x0010),
                                                Tag(0x0020, 0x0052),
                                                Tag(0x0020, 0x0200),
                                                Tag(0x0020, 0x4000),
                                                Tag(0x0040, 0x0275),
                                                Tag(0x0040, 0xA124),
                                                Tag(0x0040, 0xA730),
                                                Tag(0x0088, 0x0140),
                                                Tag(0x3006, 0x0024),
                                                Tag(0x3006, 0x00C2)
};

gdcmAnonymizerDicomviewer::~gdcmAnonymizerDicomviewer()
{
}

bool gdcmAnonymizerDicomviewer::Empty(Tag const &t)
{
    
    return Replace(t, "", 0);
}

bool gdcmAnonymizerDicomviewer::Remove(Tag const &t)
{
    if (t.GetGroup() < 0x0008) return false;
    DataSet &ds = F->GetDataSet();
    return ds.Remove(t) == 1;
}

bool gdcmAnonymizerDicomviewer::Replace(Tag const &t, const char *value)
{
    size_t len = 0;
    if (value)
    {
        len = strlen(value);
    }
    return Replace(t, value, len);
}

bool gdcmAnonymizerDicomviewer::Replace(Tag const &t, const char *value, VL const &vl)
{
    if (t.GetGroup() < 0x0008) return false;
    static const Global &g = GlobalInstance;
    static const Dicts &dicts = g.GetDicts();
    DataSet &ds = F->GetDataSet();
    
    bool ret = false;
    if (t.IsPrivate())
    {
        
        if (vl == 0)
        {
            if (ds.FindDataElement(t))
            {
                DataElement de (ds.GetDataElement(t));
                if (de.GetVR() != VR::INVALID)
                {
                    if (de.GetVR() == VR::SQ)
                    {
                        gdcmDebugMacro("Cannot replace a VR:SQ");
                        return false;
                    }
                }
                de.SetByteValue("", vl);
                ds.Insert(de);
                ret = true;
            }
            else
            {
                
                assert(0 && "TODO");
                ret = false;
            }
        }
    }
    else
    {
        
        assert(t.IsPublic());
        const DictEntry &dictentry = dicts.GetDictEntry(t);
        if (dictentry.GetVR() == VR::INVALID
          || dictentry.GetVR() == VR::UN
          || dictentry.GetVR() == VR::SQ)
        {
            
            if (dictentry.GetVR() == VR::SQ && vl == 0 && value && *value == 0)
            {
                DataElement de(t);
                de.SetVR(VR::SQ);
                
                ds.Replace(de);
            }
            else
            {
                
                gdcmWarningMacro("Cannot process tag: " << t << " with vr: " << dictentry.GetVR());
            }
            
        }
        else if (dictentry.GetVR() & VR::VRBINARY)
        {
            if (vl == 0)
            {
                DataElement de(t);
                if (ds.FindDataElement(t))
                {
                    de.SetVR(ds.GetDataElement(t).GetVR());
                }
                else
                {
                    de.SetVR(dictentry.GetVR());
                }
                de.SetByteValue("", 0);
                ds.Replace(de);
                ret = true;
            }
            else
            {
                gdcmWarningMacro("You need to explicitely specify the length for this type of vr: " << dictentry.GetVR());
                ret = false;
            }
#if 0
            StringFilter sf;
            sf.SetFile(*F);
            std::string s = sf.FromString(t, value, vl);
            DataElement de(t);
            if (ds.FindDataElement(t))
            {
                de.SetVR(ds.GetDataElement(t).GetVR());
            }
            else
            {
                de.SetVR(dictentry.GetVR());
            }
            de.SetByteValue(s.c_str(), s.size());
            ds.Replace(de);
            ret = true;
#endif
        }
        else
        {
            
            assert(dictentry.GetVR() & VR::VRASCII);
            if (value)
            {
                std::string padded(value, vl);
                
                if (vl.IsOdd())
                {
                    if (dictentry.GetVR() == VR::UI)
                    {
                        
                    }
                    else
                    {
                        padded += " ";
                    }
                }
                
                
                DataElement de(t);
                if (ds.FindDataElement(t))
                {
                    de.SetVR(ds.GetDataElement(t).GetVR());
                }
                else
                {
                    de.SetVR(dictentry.GetVR());
                }
                de.SetByteValue(padded.c_str(), padded.size());
                ds.Replace(de);
                ret = true;
            }
        }
    }
    return ret;
}

static bool Anonymizer_RemoveRetired(File const &file, DataSet &ds)
{
    static const Global &g = GlobalInstance;
    static const Dicts &dicts = g.GetDicts();
    static const Dict &pubdict = dicts.GetPublicDict();
    DataSet::Iterator it = ds.Begin();
    for (; it != ds.End();)
    {
        const DataElement &de1 = *it;
        
        DataSet::Iterator dup = it;
        ++it;
        if (de1.GetTag().IsPublic())
        {
            const DictEntry &entry = pubdict.GetDictEntry(de1.GetTag());
            if (entry.GetRetired())
            {
                ds.GetDES().erase(dup);
            }
        }
        else
        {
            const DataElement &de = *dup;
            VR vr = DataSetHelper::ComputeVR(file, ds, de.GetTag());
            if (vr.Compatible(VR::SQ))
            {
                SmartPointer<SequenceOfItems> sq = de.GetValueAsSQ();
                if (sq)
                {
                    unsigned int n = sq->GetNumberOfItems();
                    for (unsigned int i = 1; i <= n; i++) 
                    {
                        Item &item = sq->GetItem(i);
                        DataSet &nested = item.GetNestedDataSet();
                        Anonymizer_RemoveRetired(file, nested);
                    }
                    DataElement de_dup = *dup;
                    de_dup.SetValue(*sq);
                    de_dup.SetVLToUndefined(); 
                    ds.Replace(de_dup);
                }
            }
        }
    }
    return true;
}

bool gdcmAnonymizerDicomviewer::RemoveRetired()
{
    DataSet &ds = F->GetDataSet();
    return Anonymizer_RemoveRetired(*F, ds);
}

static bool Anonymizer_RemoveGroupLength(File const &file, DataSet &ds)
{
    DataSet::Iterator it = ds.Begin();
    for (; it != ds.End();)
    {
        const DataElement &de1 = *it;
        
        DataSet::Iterator dup = it;
        ++it;
        if (de1.GetTag().IsGroupLength())
        {
            ds.GetDES().erase(dup);
        }
        else
        {
            const DataElement &de = *dup;
            VR vr = DataSetHelper::ComputeVR(file, ds, de.GetTag());
            if (vr.Compatible(VR::SQ))
            {
                SmartPointer<SequenceOfItems> sq = de.GetValueAsSQ();
                if (sq)
                {
                    unsigned int n = sq->GetNumberOfItems();
                    for (unsigned int i = 1; i <= n; i++) 
                    {
                        Item &item = sq->GetItem(i);
                        DataSet &nested = item.GetNestedDataSet();
                        Anonymizer_RemoveGroupLength(file, nested);
                    }
                    DataElement de_dup = *dup;
                    de_dup.SetValue(*sq);
                    de_dup.SetVLToUndefined(); 
                    ds.Replace(de_dup);
                }
            }
        }
    }
    return true;
}

bool gdcmAnonymizerDicomviewer::RemoveGroupLength()
{
    DataSet &ds = F->GetDataSet();
    return Anonymizer_RemoveGroupLength(*F, ds);
}

static bool Anonymizer_RemovePrivateTags(File const &file, DataSet &ds)
{
    DataSet::Iterator it = ds.Begin();
    for (; it != ds.End();)
    {
        const DataElement &de1 = *it;
        
        DataSet::Iterator dup = it;
        ++it;
        if (de1.GetTag().IsPrivate())
        {
            ds.GetDES().erase(dup);
        }
        else
        {
            const DataElement &de = *dup;
            VR vr = DataSetHelper::ComputeVR(file, ds, de.GetTag());
            if (vr.Compatible(VR::SQ))
            {
                SmartPointer<SequenceOfItems> sq = de.GetValueAsSQ();
                if (sq)
                {
                    unsigned int n = sq->GetNumberOfItems();
                    for (unsigned int i = 1; i <= n; i++) 
                    {
                        Item &item = sq->GetItem(i);
                        DataSet &nested = item.GetNestedDataSet();
                        Anonymizer_RemovePrivateTags(file, nested);
                    }
                    DataElement de_dup = *dup;
                    de_dup.SetValue(*sq);
                    de_dup.SetVLToUndefined(); 
                    ds.Replace(de_dup);
                }
            }
        }
    }
    return true;
}

bool gdcmAnonymizerDicomviewer::RemovePrivateTags()
{
    DataSet &ds = F->GetDataSet();
    return Anonymizer_RemovePrivateTags(*F, ds);
}


                       
                                                                    
                                                 
                                                                               
                                                                                   
                   
                                                
  
bool gdcmAnonymizerDicomviewer::BasicApplicationLevelConfidentialityProfile(bool deidentify)
{
    this->InvokeEvent(StartEvent());
    bool ret;
    if (deidentify)
        ret = BasicApplicationLevelConfidentialityProfile1();
    this->InvokeEvent(EndEvent());
    return ret;
}

std::vector<Tag> gdcmAnonymizerDicomviewer::GetBasicApplicationLevelConfidentialityProfileAttributes()
{
    static const unsigned int deidSize = sizeof(Tag);
    static const unsigned int numDeIds = sizeof(BasicApplicationLevelConfidentialityProfileAttributes) / deidSize;
    static const Tag *start = BasicApplicationLevelConfidentialityProfileAttributes;
    static const Tag *end = start + numDeIds;
    return std::vector<Tag>(start, end);
}

bool gdcmAnonymizerDicomviewer::CheckIfSequenceContainsAttributeToAnonymize(File const &file, SequenceOfItems *sqi) const
{
    static const unsigned int deidSize = sizeof(Tag);
    static const unsigned int numDeIds = sizeof(BasicApplicationLevelConfidentialityProfileAttributes) / deidSize;
    static const Tag *start = BasicApplicationLevelConfidentialityProfileAttributes;
    static const Tag *end = start + numDeIds;

    bool found = false;
    for (const Tag *ptr = start; ptr != end && !found; ++ptr)
    {
        const Tag& tag = *ptr;
        found = sqi->FindDataElement(tag);
    }
    
    if (found) return true;

    
    unsigned int n = sqi->GetNumberOfItems();
    for (unsigned int i = 1; i <= n; i++) 
    {
        Item &item = sqi->GetItem(i);
        DataSet &nested = item.GetNestedDataSet();
        DataSet::Iterator it = nested.Begin();
        for (; it != nested.End() && !found; ++it)
        {
            const DataElement &de = *it;
            VR vr = DataSetHelper::ComputeVR(file, nested, de.GetTag());
            SmartPointer<SequenceOfItems> sqi2 = 0;
            if (vr == VR::SQ)
            {
                sqi2 = de.GetValueAsSQ();
            }
            if (sqi2)
            {
                found = CheckIfSequenceContainsAttributeToAnonymize(file, sqi2);
            }
        }
    }

    return found;
}







bool gdcmAnonymizerDicomviewer::BasicApplicationLevelConfidentialityProfile1()
{
    DataSet &ds = F->GetDataSet();
    if (ds.FindDataElement(Tag(0x0400, 0x0500))
      || ds.FindDataElement(Tag(0x0012, 0x0062))
      || ds.FindDataElement(Tag(0x0012, 0x0063)))
    {
        gdcmDebugMacro("EncryptedContentTransferSyntax Attribute is present !");
        return false;
    }

  
  
  
  
  

  
  

  
  
  
  
  
  
  
  
    try
    {
        RecurseDataSet(F->GetDataSet());
    }
    catch(std::exception &ex)
    {
        gdcmDebugMacro("Problem during RecurseDataSet");
        return false;
    }
    catch(...)
    {
        gdcmDebugMacro("Unknown Problem during RecurseDataSet");
        return false;
    }

    this->InvokeEvent(IterationEvent());

    
    RemoveGroupLength();

    
    

    
    
    
    Replace(Tag(0x0012, 0x0062), "YES");
    Replace(Tag(0x0012, 0x0063), "BASIC APPLICATION LEVEL CONFIDENTIALITY PROFILE");

    this->InvokeEvent(IterationEvent());

    return true;
}

bool IsVRUI(Tag const &tag)
{
    static const Global &g = Global::GetInstance();
    static const Dicts &dicts = g.GetDicts();
    const DictEntry &dictentry = dicts.GetDictEntry(tag);
    if (dictentry.GetVR() == VR::UI) return true;
    
    
    
    
    
    
    return false;
}

static const Tag SpecialTypeTags[] = {
                             Tag(0x0010, 0x0010),
                             Tag(0x0010, 0x0020),
                             Tag(0x0020, 0x0010),
                             Tag(0x0020, 0x0011)
};

bool gdcmAnonymizerDicomviewer::CanEmptyTag(Tag const &tag, const IOD &iod) const
{
    static const Global &g = Global::GetInstance();
    
    static const Defs &defs = g.GetDefs();
    const DataSet &ds = F->GetDataSet();
    (void)ds;
    
    Type t = iod.GetTypeFromTag(defs, tag);
    

    gdcmDebugMacro("Type for tag=" << tag << " is " << t);

    

    if (t == Type::T1 || t == Type::T1C)
    {
        return false;
    }
    
    
    
    if (t == Type::UNKNOWN)
    {
        return true;
    }

    
    
       
                                                                  
                                              
                                                                    
                                   
                                
       

                                                                       
                 
               
                    
                                                                   
                       

              
     
    static const unsigned int deidSize = sizeof(Tag);
    static const unsigned int numDeIds = sizeof(SpecialTypeTags) / deidSize;

    bool b = std::binary_search(SpecialTypeTags, SpecialTypeTags + numDeIds, tag);

    
    
    
    return !b;
}

bool gdcmAnonymizerDicomviewer::BALCPProtect(DataSet &ds, Tag const &tag, IOD const &iod)
{
    
    assert(ds.FindDataElement(tag));

    AnonymizeEvent ae;
    ae.SetTag(tag);
    this->InvokeEvent(ae);

    typedef std::pair<Tag, std::string> TagValueKey;
    typedef std::map<TagValueKey, std::string> DummyMapNonUIDTags;
    typedef std::map<std::string, std::string> DummyMapUIDTags;
    static DummyMapNonUIDTags dummyMapNonUIDTags;
    static DummyMapUIDTags dummyMapUIDTags;

    bool canempty = CanEmptyTag(tag, iod);
    if (!canempty)
    {
        DataElement copy;
        copy = ds.GetDataElement(tag);

        if (IsVRUI(tag))
        {
            std::string UIDToAnonymize = "";
            gdcm::UIDGenerator uid;

            if (!copy.IsEmpty())
            {
                if (const ByteValue *bv = copy.GetByteValue())
                {
                    UIDToAnonymize = std::string(bv->GetPointer(), bv->GetLength());
                }
            }

            std::string anonymizedUID = "";
            if (!UIDToAnonymize.empty())
            {
                if (dummyMapUIDTags.count(UIDToAnonymize) == 0)
                {
                    anonymizedUID = uid.Generate();
                    dummyMapUIDTags[UIDToAnonymize] = anonymizedUID;
                    
                }
                else
                {
                    anonymizedUID = dummyMapUIDTags[UIDToAnonymize];
                    
                }
            }
            else
            {
                
                
                anonymizedUID = uid.Generate();
            }

            copy.SetByteValue(anonymizedUID.c_str(), anonymizedUID.size());
            ds.Replace(copy);
        }
        else
        {
            TagValueKey tvk;
            tvk.first = tag;

            assert(dummyMapNonUIDTags.count(tvk) == 0 || dummyMapNonUIDTags.count(tvk) == 1);
            if (dummyMapNonUIDTags.count(tvk) == 0)
            {
                const char *ret = DummyValueGenerator::Generate(tvk.second.c_str());
                if (ret)
                {
                    dummyMapNonUIDTags[tvk] = ret;
                }
                else
                    dummyMapNonUIDTags[tvk] = "";
            }

            std::string &v = dummyMapNonUIDTags[tvk];
            copy.SetByteValue(v.c_str(), v.size());
        }
        ds.Replace(copy);
    }
    else
    {
        
        DataElement copy = ds.GetDataElement(tag);
        copy.Empty();
        ds.Replace(copy);
    }
    return true;
}

void gdcmAnonymizerDicomviewer::RecurseDataSet(DataSet &ds)
{
    if (ds.IsEmpty()) return;

    static const unsigned int deidSize = sizeof(Tag);
    static const unsigned int numDeIds = sizeof(BasicApplicationLevelConfidentialityProfileAttributes) / deidSize;
    static const Tag *start = BasicApplicationLevelConfidentialityProfileAttributes;
    static const Tag *end = start + numDeIds;

    static const Global &g = Global::GetInstance();
    static const Defs &defs = g.GetDefs();
    const IOD& iod = defs.GetIODFromFile(*F);

    for (const Tag *ptr = start; ptr != end; ++ptr)
    {
        const Tag& tag = *ptr;
        
        if (ds.FindDataElement(tag))
        {
            BALCPProtect(ds, tag, iod);
        }
    }

    DataSet::ConstIterator it = ds.Begin();
    for (; it != ds.End();      )
    {
        assert(it != ds.End());
        DataElement de = *it; ++it;
        
        VR vr = DataSetHelper::ComputeVR(*F, ds, de.GetTag());
        SmartPointer<SequenceOfItems> sqi = 0;
        if (vr == VR::SQ)
        {
            sqi = de.GetValueAsSQ();
        }
        if (sqi)
        {
            de.SetValue(*sqi); 
            de.SetVLToUndefined();
            assert(sqi->IsUndefinedLength());
            
            
            unsigned int n = sqi->GetNumberOfItems();
            for (unsigned int i = 1; i <= n; ++i)
            {
                Item &item = sqi->GetItem(i);
                DataSet &nested = item.GetNestedDataSet();
                RecurseDataSet(nested);
            }
        }
        ds.Replace(de);
    }
}











} 
